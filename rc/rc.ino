#include "configure.hpp"
#include "events.h"
#include "joystic.hpp"
#include "log.h"
#include "serial.h"
#include "transmitter.hpp"

#include <Adafruit_ADS1X15.h>

static constexpr bool DEBUG = false;

#define LED 8

Adafruit_ADS1115 g_adc;

JoysticT</*pins:*/0, 1, /*scale module limits:*/ 190, 300> g_R(g_adc);
JoysticT</*pins:*/3, 2, /*scale module limits:*/ 190, 300> g_L(g_adc);

Configure g_configure;
Transmitter g_transmitter;
SerialIn g_serial;

class RC final: private IEventHandler
{
    class LeftJoysticHandler final : public IJoysticHandler {
      void handle_y_change(int16_t v) override {
        g_transmitter.set_left_speed(v);
        LOG("L: ");
        LOGn(v);
      }

      void handle_x_change(int16_t v) override {
        //...
      }
    };

    class RightJoysticHandler final : public IJoysticHandler {
      void handle_y_change(int16_t v) override {
        g_transmitter.set_right_speed(v);
        LOG("R: ");
        LOGn(v);
      }

      void handle_x_change(int16_t v) override {
        // ...
      }
    };
private:
    void handle_calibrate_left() override {
      g_configure.calibrate(g_L);
    }

    void handle_calibrate_right() override {
      g_configure.calibrate(g_R);
    }

    void handle_throttle_left(int16_t speed)  override {
      //comes from console
      g_transmitter.set_left_speed(speed);
    }

    void handle_throttle_right(int16_t speed) override {
      //comes from console
      g_transmitter.set_right_speed(speed);
    }

    void handle_show_left_x_limits() override {
      print_limits("Lx", g_L.x_offset(), g_L.x_min(), g_L.x_max());
    }
    void handle_show_left_y_limits() override {
      print_limits("Ly", g_L.y_offset(), g_L.y_min(), g_L.y_max());
    }
    void handle_show_right_x_limits() override {
      print_limits("Rx", g_R.x_offset(), g_R.x_min(), g_R.x_max());
    }
    void handle_show_right_y_limits() override {
      print_limits("Ry", g_R.y_offset(), g_R.y_min(), g_R.y_max());
    }

    static void print_limits(
        const char * name, uint16_t offset, int16_t v_min, int16_t v_max)
    {
      Serial.print(name); Serial.print(": "); Serial.print(offset);
      Serial.print(" ["); Serial.print(v_min); Serial.print(", ");
      Serial.print(v_max); Serial.println("]");
    }

public:
    void begin() {
      g_serial.begin(*this);
      g_L.begin(m_joystick_left);
      g_R.begin(m_joystick_right);
    }

private:
    LeftJoysticHandler m_joystick_left;
    RightJoysticHandler m_joystick_right;
} g_rc;


void setup()
{
  Serial.begin(11520);	  // Debugging only
  delay(200);


  if (!Joystic::setup(g_adc)) {
    Serial.println("Can't setup Joysitcs/ADC");
    while(true);
  }

  LOGn("Reading Left joystic configuration...");
  if (!g_configure.setup(g_L)) {
    LOGn("Calibrationg Left joystik");
    g_configure.calibrate(g_L);
  }

  LOGn("Reading Right joystic configuration...");
  if (!g_configure.setup(g_R)) {
      LOGn("Calibrationg Right joystik");
    g_configure.calibrate(g_R);
  }

  g_rc.begin();

  if (!g_transmitter.setup()) {
    LOGn("Can't initialize radio transmittor.");
    while(true);
  }

  analogSetAttenuation(ADC_11db);
  analogReadResolution(12);
  LOGn("Initialized!");

}


void loop()
{
  g_transmitter.loop();
  g_serial.loop();
  g_L.loop();
  g_R.loop();

  //static long long last_raw = 0;
  //static const int N = 10;
  //long long raw = 0;
  //for (int i = 0; i < N; ++i) {
  //  raw += analogReadMilliVolts(0);
  //  delay(2);
  //}
  //raw /= N;

  //if (last_raw != raw) {
  //  last_raw = raw;
  //  Serial.print("\r           \r");
  //  Serial.print(raw);
  //}

  //static uint16_t last_L = 0;
  //static uint16_t last_R = 0;
  //  //const auto value_L = g_L.y();
  //  const int16_t value_R = g_R.raw_y();
  //  if (/*abs(last_L - value_L) > 1 ||*/ abs(last_R - value_R) > 1) {
  //   //last_L = value_L;
  //   last_R = value_R;
  //   int16_t filter = g_R.filter_y(value_R);
  //   int16_t map_filter = g_R.map_y(filter);

  //   Serial.print("\r                                 \r");
  //   //Serial.print(value_L);
  //   //Serial.print("\t");
  //   //Serial.print(g_L.mapY());
  //   //Serial.print("\t|");
  //   Serial.print(value_R);
  //   Serial.print("\t");
  //   Serial.print(filter);
  //   Serial.print("\t");
  //   Serial.print(map_filter);
  //   Serial.print("\t");
  //   Serial.println(g_R.map_y(value_R));
  //   Serial.flush();
  // }
}
