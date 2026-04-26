#include "led-register.hpp"
#include "log.h"
#include "motor.hpp"
#include "radio.hpp"
#include "volt-meter.hpp"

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

#define TX  1  /*fake for RH library*/
#define PTT A7 /*fake for RH library*/

static constexpr bool LOGs = true; // Enables LOGs

VoltMeter<S_PWR, 2000/*ms*/> g_volt_meter;
LedRegistor<DATA, LATCH, CLOCK> g_led_register;

Motor g_motor_R {IN1, IN2, ENA};
Motor g_motor_L {IN3, IN4, ENB};
Radio g_radio {RX, TX, PTT};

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

class RC_Car final
  : public Radio::IEventHandler
  , public BatteryVoltage::IEventHandler
{
  void handle_left_motor(bool is_forward, uint16_t speed) override {
    g_motor_L.set(is_forward, speed);
  }

  void handle_right_motor(bool is_forward, uint16_t speed) override {
   g_motor_R.set(is_forward, speed);
  }

  void handle_remote_lost() override {
    g_motor_L.set(false, 0);
    g_motor_R.set(false, 0);
    g_led_register.set_remote_is_connected(false);
  }

  void handle_remote_joined() override {
    g_led_register.set_remote_is_connected();
  }

private:
  void handle_battery_level_changed(const BatteryVoltage::Level level) override {
    g_led_register.set_battery_level(level);
  }

} g_event_handler;


void setup()
{
    Serial.begin(9600);
    delay(500);

    Motor::setup();

    g_volt_meter.begin(g_event_handler);
    g_led_register.setup();

    pinMode(SERVO, OUTPUT);

    if (!g_radio.begin(g_event_handler)) {
      LOGn("Radio failed");
      while(true);
    }

    LOGn("Initialized!");
}

void loop() {
  g_motor_R.actualize();
  g_motor_L.actualize();
  g_radio.loop();
  g_volt_meter.loop();
  g_led_register.loop();
  //serial_loop();
}
