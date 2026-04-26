#pragma once

#include "volt-meter.hpp"

template<uint8_t DATA, uint8_t LATCH, uint8_t CLOCK, unsigned PERIOD_MS = 1000>
class LedRegistor {

public:
  LedRegistor(const BatteryVoltage & batt)
    : m_battery(batt)
  {}


  static setup() {
    pinMode(DATA, OUTPUT);
    pinMode(LATCH, OUTPUT);
    pinMode(CLOCK, OUTPUT);
  }

  void loop() {
    auto now = millis();

    auto elapsed = now - m_last;
    if (elapsed < PERIOD_MS) {
      if (m_last_level != BatteryVoltage::Critical) {
        return;
      }
      //Serial.print('.');
      byte grb = (elapsed / (PERIOD_MS / 200)) & 0b1 ? 0b000 : 0b010;
      m_state = grb << 5 | m_state & 0b00011111;
      return actualize();
    }
    m_last = now;

    auto level = m_battery.level();

    //Serial.print("lvl: ");
    //Serial.print(level);
    //Serial.print("; last: ");
    //Serial.println(m_last_level);
    if (level == m_last_level) {
      return;
    }
    m_last_level = level;

    //green, red, blue
    byte grb = 0;
    switch (level) {
      case BatteryVoltage::Unknown:
        grb = 0b000; break; // ~white
      case BatteryVoltage::Full:
        grb = 0b100; break; // Green
      case BatteryVoltage::Good:
        grb = 0b101; break; // Green + Blue
      case BatteryVoltage::Medium:
        grb = 0b001; break; //  Blue
      case BatteryVoltage::Low:
        grb = 0b011; break; //  Red + Blue
      case BatteryVoltage::Empty:
        grb = 0b010; break; //  Red
      case BatteryVoltage::Critical:
        grb = 0b000; break; // blinking red
    }

    m_state = grb << 5 | m_state & 0b00011111;
    actualize();
  }

private:
  void actualize() {
    digitalWrite(LATCH, LOW);
    shiftOut(DATA, CLOCK, MSBFIRST, m_state);
    digitalWrite(LATCH, HIGH);
    //Serial.print("Leds: ");
    //Serial.println(m_state, BIN);
  }

private:
  BatteryVoltage::Level m_last_level {-1};
  const BatteryVoltage & m_battery;

  byte m_state = 0;
  unsigned long m_last = 0;
};
