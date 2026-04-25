#include "led-register.hpp"
#include "motor.hpp"
#include "volt-meter.hpp"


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


VoltMeter<S_PWR, 2000/*ms*/> g_volt_meter;
LedRegistor<DATA, LATCH, CLOCK> g_led_register(g_volt_meter);

Motor g_motor_A {IN1, IN2, ENA};
Motor g_motor_B {IN3, IN4, ENB};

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
    Serial.println("Initialized!");

    Motor::setup();

    g_volt_meter.setup();
    g_led_register.setup();

    pinMode(SERVO, OUTPUT);

    setupReceiver(RX);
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

		//printBuffer(buf, num);

    if (num == 3 || num == 6) {
      bool is_forward = true;
      uint16_t val = buf[1] << 8 | buf[2];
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

      if (num == 6) {
        is_forward = true;
        val = buf[4] << 8 | buf[5];
        switch (buf[3]) {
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
            Serial.println("Unknown 6 bytes command...");
        }
      }
    }
    else {
      Serial.println("Unknown command...");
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
