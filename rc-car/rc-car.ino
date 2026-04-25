#include "led-register.hpp"
#include "motor.hpp"
#include "volt-meter.hpp"

#include <RH_ASK.h>
#include <SPI.h>

//#include <cstdint>
//
//NANO: PWM - D3, D5, D6, D9, D10, D11
// D5/D6 - 980Hz
// all the rest 590Hz
//
// Hardware iterrupt on D2 and D3

#define LED 0

#define ENA 10
#define IN1 11
#define IN2 12

#define IN3 7
#define IN4 8
#define ENB 9

#define S_PWR A0 /*yello*/
#define SERVO A1 /*orange*/

#define RX    6 /*blue*/
#define CLOCK 5 /*green*/
#define LATCH 4 /*yello*/
#define DATA  3 /*orange*/

static constexpr bool DEBUG = 0;

VoltMeter<S_PWR, 2000/*ms*/> g_volt_meter;
LedRegistor<DATA, LATCH, CLOCK> g_led_register(g_volt_meter);

Motor g_motor_A {IN1, IN2, ENA};
Motor g_motor_B {IN3, IN4, ENB};

RH_ASK rf_driver(2000, RX, 1, A7);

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


void setup()
{
    Serial.begin(9600);
    delay(500);

    Motor::setup();

    g_volt_meter.setup();
    g_led_register.setup();

    pinMode(SERVO, OUTPUT);

    //setupReceiver(RX);
    if (!rf_driver.init()) {
      Serial.println("Can't initialize radio");
      while(true);
    }
    delay(200);

    Serial.println("Initialized!");
}


void print_buffer(const uint8_t * const buffer, const int8_t size)
{
  if (!DEBUG) {
    return;
  }

  for (size_t i = 0; i < size; i++) {
    if (buffer[i] < 0x10) {
      Serial.print('0');
    }
    Serial.print(buffer[i], HEX);
    Serial.print(' ');
  }
  Serial.print('\n');
  Serial.flush();
}

uint16_t read_value(uint8_t * p) { return p[0] << 8 | p[1]; }

size_t handle_command(byte * p, size_t len)
{
	if (len < 1) return 0; //sanity

	switch(auto cmd = p[0]) {
  case 'z':
  case 'Z':
		LOG('.');
		return 1;

	case 't':
		if (len < 3) return 0;
		//moveServo(read_value(token + 1));
		return 3;

  case 'L':
	case 'l':
		if (len < 3) return 0;
    {
      const auto value = read_value(p + 1);
      LOG(cmd); LOG(" -> "); LOGn(value);
      g_motor_B.set(/*forward*/ cmd == 'l' ? true : false, value);
    }
		return 3;

  case 'R':
	case 'r':
		if (len < 3) return 0;
    {
      const auto value = read_value(p + 1);
      LOG(cmd); LOG(" -> "); LOGn(value);
      g_motor_A.set(/*forward*/ cmd == 'r' ? true : false, value);
    }
		return 3;
	default:
		return 0;
	}
}

void radio_loop() {
  byte buf[RH_ASK_MAX_MESSAGE_LEN];
  uint8_t buflen = sizeof(buf);

  if (rf_driver.recv(buf, &buflen)) {
    print_buffer(buf, buflen);
		short len = buflen;
		for (auto p = buf; len > 0;) {
			const auto consumed = handle_command(p, len);
			if (!consumed) {
			  LOG("Can't handle command(skip the rest): ");
        print_buffer(p, len);
				return;
			}
      LOG("consumed: ");
      LOGn(consumed);
			p += consumed;
			len -= consumed;
	  }
  }
  else {
    static long long last = 0;
    const auto now = millis();
    if (now - last > 2000) {
      last = now;
      LOG('-');
    }
  }
}

void loop() {
  radio_loop();

  g_motor_A.actualize();
  g_motor_B.actualize();
  g_volt_meter.loop();
  g_led_register.loop();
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
