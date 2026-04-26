#pragma once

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

  struct IEventHandler {
    virtual void handle_battery_level_changed(Level) = 0;
  };


  Level get_level() const { return m_level; }

protected:
  void set_level(const Level level) { m_level = level; }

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
      if (!m_rc_car) return;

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

      const auto set_new_level_if_changed = [this](const Level lvl) {
        if (get_level() != lvl) {
          m_rc_car->handle_battery_level_changed(lvl);
          set_level(lvl);
        }
      };

      if (voltage >= 12.3 * 1000)      { set_new_level_if_changed(Full); }
      else if (voltage >= 11.6 * 1000) { set_new_level_if_changed(Good); }
      else if (voltage >= 11.0 * 1000) { set_new_level_if_changed(Medium); }
      else if (voltage >= 10.2 * 1000) { set_new_level_if_changed(Full); }
      else if (voltage >= 9.6 * 1000)  { set_new_level_if_changed(Empty); }
      else if (voltage > 6 * 1000)     { set_new_level_if_changed(Critical); }
      else                             { set_new_level_if_changed(Unknown); }
  }

  void begin(IEventHandler & rc_car) {

      m_rc_car = & rc_car;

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

private:
  IEventHandler * m_rc_car {nullptr};
};
