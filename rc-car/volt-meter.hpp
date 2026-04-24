#pragma once

//#include <Wire.h>
//#include <Adafruit_GFX.h>
//#include <Adafruit_SSD1306.h>

//#define SCREEN_WIDTH 128 // OLED display width, in pixels
//#define SCREEN_HEIGHT 32 // OLED display height, in pixels
//Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);

class BatteryVoltage {

public:
  enum Level {
      Unknown = 0,
      Full,
      Good,
      Medium,
      Low,
      Empty,
      Critical,
  };

  Level level() const
  {
      return m_level;
  }

  void level(const Level level)
  {
      m_level = level;
  }

private:
  uint8_t m_level {Unknown};
};

template<uint8_t PIN, unsigned PERIOD_MS = 3000>
struct VoltMeter: public BatteryVoltage
{
  static constexpr double R1 = 100000.0;
  static constexpr double R2 =  42000.0;
  static constexpr double DIVIDER = 3.3436; // (R1+R2)/R2;// 3.334254; //(R1+R2)/R2; measured: 3.334254143646409
  static constexpr double PRECISION = 4.8000; //4958ULL / 1024; // Volts per 1 change
  static constexpr double MULT = DIVIDER * PRECISION;


  void loop()
  {
      static unsigned long s_last = 0;
      const auto now = millis();
      if (now - s_last < PERIOD_MS) {
          return;
      }

      s_last = now;
      static const int N = 10;
      unsigned long long raw = 0;
      for (int i = 0; i < N; ++i) {
          raw += analogRead(PIN);
          delay(2);
      }
      raw /= N;

      double voltage = raw * MULT;

      if (voltage >= 12.3 * 1000) {
          level(Full);
      }
      else if (voltage >= 11.6 * 1000) {
          level(Good);
      }
      else if (voltage >= 11.0 * 1000) {
          level(Medium);
      }
      else if (voltage >= 10.2 * 1000) {
          level(Low);
      }
      else if (voltage >= 9.6 * 1000) {
          level(Empty);
      }
      else if (voltage > 6 * 1000) {
          level(Critical);
      }
      else {
          level(Unknown);
      }
  }

  void setup() {
      pinMode(PIN, INPUT); // optional
                         //
      // if(!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
      //   Serial.println("Can't initialize!");
      //   for(;;); // Don't proceed, loop forever
      // }


      // display.clearDisplay();
      // display.setTextSize(2);
      // display.setTextColor(SSD1306_WHITE);
      // display.setCursor(0,2);
      // display.println("Hello!");
      // display.display();

  }

};
