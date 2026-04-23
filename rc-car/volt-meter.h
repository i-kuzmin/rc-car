#pragma once

template<uint8_t PIN>
struct VoltMeter
{
  static constexpr double R1 = 100000.0;
  static constexpr double R2 =  42000.0;
  static constexpr double DIVIDER = 3.334254; //(R1+R2)/R2; measured: 3.334254143646409
  static constexpr double PRECISION = 4958ULL / 1024; // Volts per 1 change
  static constexpr double MULT = DIVIDER * PRECISION;

  void loop()
  {
    static unsigned long s_last = 0;
    const auto now = millis();
    if (now - s_last > 3000) {
      s_last = now;
      static const int N = 10;
      long long raw = 0;
      for (int i = 0; i < N; ++i) {
        raw += analogRead(PIN);
        delay(2);
      }
      raw /= N;

      Serial.print("r: ");
      Serial.print((unsigned long)raw);
      Serial.print("mV; adj: ");
      Serial.print(double(raw) * MULT);
      Serial.println("mV");
    }
  }

  void setup() {
    pinMode(PIN, INPUT); // optional
  }

};
