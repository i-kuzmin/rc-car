#include "volt-meter.h"

//#include <RH_ASK.h>
//#include <SPI.h> // Not actually used but needed to compile
//#include <cstdint>
//
//NANO: PWM - D3, D5, D6, D9, D10, D11
// D5/D6 - 980Hz
// all the rest 590Hz
//
// Hardware iterrupt on D2 and D3

//#define DEBUG 1

// 0X3C or 0X3D
// #define I2C_ADDRESS 0x3C
//
#include <TinyRF_RX.h>

#define LED 0

#define ENA 10
#define IN1 11
#define IN2 12

#define IN3 7
#define IN4 8
#define ENB 9

#define SERVO A0
#define S_PWR A1

#define RX 2
#define CLOCK 3
#define LATCH 4
#define DATA  5


VoltMeter<S_PWR> g_volt_meter;

const char * pin_name(uint8_t pin)
{
  switch (pin) {
	case IN1: return "IN1";
	case IN2: return "IN2";
	case IN3: return "IN3";
	case IN4: return "IN4";
	case ENA: return "INA";
	case ENB: return "INB";
  default: return "?";
	}
}


struct Motor {
  void set(const bool forward, const uint16_t speed)
  {
    m_target.forward = forward;
    m_target.speed = speed;

    actualize();
  }

  void actualize() {
    if (m_current.forward != m_target.forward) {
      set_is_forward(m_target.forward);
    }
    if (m_current.speed != m_target.speed) {
      set_speed(m_target.speed);
    }
  }

  static void setup();
  static volatile uint16_t & pin_2_reg(const uint8_t pin);

  Motor(uint8_t pin1, uint8_t pin2, uint8_t enx)
    : m_pin1(pin1)
    , m_pin2(pin2)
    , m_enx(pin_2_reg(enx))
  {
    pinMode(pin1, OUTPUT);
    pinMode(pin2, OUTPUT);
    pinMode(enx, OUTPUT);

    m_enx = 0;
  }

private:
  set_speed(const uint16_t value) {
    m_enx = value;
    m_current.speed = value;

		Serial.print(": ");
		Serial.println(value);
  }

  set_is_forward(const bool is_fwd) {
	  const auto p1v = is_fwd ? HIGH : LOW;
	  const auto p2v = is_fwd ? LOW : HIGH;
    digitalWrite(m_pin1, p1v);
    digitalWrite(m_pin2, p2v);
    m_current.forward = is_fwd;

		Serial.print(pin_name(m_pin1));
		Serial.print(": ");
		Serial.print(p1v);
		Serial.print("; ");

		Serial.print(pin_name(m_pin2));
		Serial.print(": ");
		Serial.println(p2v);
  }

private:
  struct State
  {
   bool forward = true;
   uint16_t speed = 0;
	} m_current, m_target;

  const uint8_t m_pin1;
  const uint8_t m_pin2;
  volatile uint16_t & m_enx;

}
 g_motor_A{IN1, IN2, ENA},
 g_motor_B{IN3, IN4, ENB};


struct LedRegistor {
  static setup() {
    pinMode(DATA, OUTPUT);
    pinMode(LATCH, OUTPUT);
    pinMode(CLOCK, OUTPUT);
  }

  void loop() {
    auto now = millis();

    static const byte values[] = {
      //0b00000001,
      //0b00000010,
      //0b00000100,
      //0b00001000,
      //0b00010000,
      0b11111000,
      0b10101000,
      //0b00100000,
      //0b01000000,
      //0b10000000
    };

    if (now - m_last < 1000) {
      return;
    }

    m_last = now;

    digitalWrite(LATCH, LOW);
    shiftOut(DATA, CLOCK, MSBFIRST, values[m_state++ % sizeof(values)]);
    digitalWrite(LATCH, HIGH);
    Serial.print("Register outpu: ");
    Serial.println(values[m_state % sizeof(values)], BIN);
  }

private:
  byte m_state = 0;
  unsigned long m_last = 0;
} g_LEDs;

volatile uint16_t & Motor::pin_2_reg(const uint8_t pin)
{
  switch(pin) {
  case 9: return OCR1A;
  case 10: return OCR1B;
  default:
    Serial.print("Unexpected PIN");
    while(true) {
      delay(1000);
    }
    return OCR1B;
  }
}

void blink(int freq, int count, int pose = 1000)
{
  for (int i = count; i > 0; --i) {
    digitalWrite(LED, HIGH);
    delay(freq);
    digitalWrite(LED, LOW);
    delay(freq);
  }
  delay(pose);
}


void moveServo(int angle)
{
  // Convert angle (0-180) to microseconds (1000-2000)
  int pulseWidth = map(angle, 0, 254, 500, 1500);

  digitalWrite(SERVO, HIGH);
  delayMicroseconds(pulseWidth);
  digitalWrite(SERVO, LOW);

  // The servo needs a ~20ms total cycle
  delayMicroseconds(20000 - pulseWidth);
}


void Motor::setup()
{
  // Setup PWM for 20KHz
  TCCR1A = 0;
  TCCR1B = 0;
  TCNT1  = 0;

   // Устанавливаем Mode 10 (PWM, Phase Correct)
  // Частота = F_CPU / (2 * Prescaler * TOP)
  // 16 000 000 / (2 * 1 * 400) = 20 000 Гц
  TCCR1A = _BV(COM1A1) | _BV(COM1B1) | _BV(WGM11);
  TCCR1B = _BV(WGM13) | _BV(CS10);
  ICR1 = 400;
}

void setup() {

  LedRegistor::setup();
  Motor::setup();

  pinMode(LED, OUTPUT);
  pinMode(SERVO, OUTPUT);

  setupReceiver(RX);

  Serial.begin(9600);
  Serial.println("Initialized!");
}


void printBuffer(uint8_t* buffer, size_t size) {
  for (size_t i = 0; i < size; i++) {
    if (buffer[i] < 0x10) {
      Serial.print('0');
    }
    Serial.print(buffer[i], HEX);
    Serial.print(' ');
  }
  Serial.print('\n');
}


void radio_loop() {
  static constexpr uint8_t buf_size = 128;
  byte buf[buf_size];
  uint8_t num = 0;

  if(TRF_ERR_SUCCESS == getReceivedData(buf, sizeof(buf), num)) {
    if (num == 0) {
      return;
    }

    if (num == 1) {
      if (buf[0] == 'z' || buf[0] == 'Z') {
        Serial.print(".");
      }
      else {
        Serial.println("Unknown command...");
		    printBuffer(buf, num);
      }
      return;
    }

		printBuffer(buf, num);

    if (num == 3) {
      bool is_forward = true;
      const uint16_t val = buf[1] << 8 | buf[2];
      switch (buf[0]) {
        //case 's':
        //case 'S':
        case 't':
          moveServo(val);
          break;

        case 'L':
          is_forward = false;
        case 'l':
          g_motor_B.set(is_forward, val);
          break;
        case 'R':
          is_forward = false;
        case 'r':
          g_motor_A.set(is_forward, val);
          break;
        default:
          Serial.println("Unknown 3 bytes command...");
      }
    }
    else {
      Serial.println("Unknown command...");
    }
  }
}


void engine_loop()
{
  g_motor_A.actualize();
  g_motor_B.actualize();
}

void loop() {
  radio_loop();
  engine_loop();
  g_volt_meter.loop();
  g_LEDs.loop();
  //serial_loop();
}




//void serial_loop()
//{
//  delay(500);
//  if (Serial.available() > 0) {
//    // Läs den första tillgängliga byten
//    char c = Serial.read();
//    switch (c) {
//    case ';':
//    case '\n':
//      return;
//    case 's':
//    case 'S':
//      break;
//    case 't':
//    case 'l':
//    case 'L':
//    case 'r':
//    case 'R':
//    {
//      uint16_t val = 0;
//      while (Serial.available() > 0) {
//        char d = Serial.read();
//        if (d >= '0' && d <= '9') {
//          val *= 10;
//          val += d - '0';
//        } else {
//          break;
//        }
//      }
//
//      bool is_forward = true;
//      switch(c){
//        case 't': moveServo(val); break;
//        case 'L': is_forward = false;
//        case 'l':
//          Serial.print("left: ");
//          Serial.println(val);
//          g_motor_B.set(is_forward, val);
//          break;
//        case 'R': is_forward = false;
//        case 'r':
//          Serial.print("right: ");
//          Serial.println(val);
//          g_motor_A.set(is_forward, val);
//          break;
//        }
//      //byte buf[2];
//      //buf[0] = byte(c);
//      //buf[1] = val;
//      //send(buf, 2);
//      //Serial.print(c);
//      //Serial.println((unsigned int) val);
//      return;
//    }
//    default:
//      Serial.print("Unknwown ");
//      Serial.println(c);
//    }
//  }
//}
