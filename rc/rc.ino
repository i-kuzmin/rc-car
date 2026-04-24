#include "configure.hpp"
#include "events.h"
#include "joystic.hpp"
#include "serial.hpp"
#include "transmitter.hpp"

#include <Adafruit_ADS1X15.h>

static constexpr bool DEBUG = true;

#define LOG(msg) if (DEBUG) { Serial.print(msg); }
#define LOGn(msg) if (DEBUG) { Serial.println(msg); }

Adafruit_ADS1115 g_ads;

JoysticT</*pins:*/0, 1, /*scale module limits:*/ 100, 400> g_R(g_ads);
JoysticT</*pins:*/3, 2, /*scale module limits:*/ 100, 400> g_L(g_ads);

Configure g_configure;



class RC final: private IEventHandler
{
    void handle_calibrate_left() override {
      g_configure.callibrate(g_L);
    }

    void handle_calibrate_right() override {
      g_configure.callibrate(g_R);
    }

    void handle_throttle_left(int16_t speed)  override {
      // send... 
    }

    void handle_throttle_right(int16_t speed) override {
      // sned
    }

public:
  void loop() {
    m_serial_in.loop();
  }

private:
  SerialIn m_serial_in {*this};

} g_event_handler;



void setup()
{
  Serial.begin(11520);	  // Debugging only

  Transmitter::setup();
  delay(500);
  LOGn("HERE");

  if (!Joystic::setup(g_ads)) {
    Serial.println("Can't setup Joysitcs/ADC");
    while(true);
  }

  LOGn("Reading Left joystic configuration...");
  if (!g_configure.setup(g_L)) {
    LOGn("Callibrating Left joystik");
    g_configure.callibrate(g_L);
  }

  LOGn("Reading Right joystic configuration...");
  if (!g_configure.setup(g_R)) {
      LOGn("Callibrating Right joystik");
    g_configure.callibrate(g_R);
  }

  LOGn("Initialized!");
}


void loop()
{
  g_event_handler.loop();
  //Transmitter::loop();

  static int16_t last_Lx = 0, last_Ly = 0,
                 last_Rx = 0, last_Ry = 0;
  if (g_ads.conversionComplete()) {
//    const int16_t Lx = g_L.dX(), Ly = g_L.dY(),
//                  Rx = g_R.dX(), Ry = g_R.dY();
//    if (last_Lx != Lx || last_Ly != Ly || last_Rx != Rx || last_Ry != Ry) {
//      last_Lx = Lx; last_Ly = Ly;
//      last_Rx = Rx; last_Ry = Ry;
    const int16_t Ly = g_L.mapY(), Ry = g_R.mapY();
    if (last_Ry != Ry || last_Ly != Ly) {

      last_Ly = Ly;
      last_Ry = Ry;

      Serial.print("L[");
      Serial.print(Ly);
      Serial.print("](");
      Serial.print(g_L.rawY());
      Serial.print("); R[");
      Serial.print(Ry);
      Serial.print("](");
      Serial.print(g_R.rawY());
      Serial.println(");");
    }
  }
  else {
    LOGn("Here");
  }
}
