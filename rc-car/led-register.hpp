#pragma once

#include "log.h"
#include "volt-meter.hpp"

template<uint8_t DATA, uint8_t LATCH, uint8_t CLOCK>
class LedRegistor {
  static constexpr bool LOGs = true;

public:
  static setup() {
    pinMode(DATA, OUTPUT);
    pinMode(LATCH, OUTPUT);
    pinMode(CLOCK, OUTPUT);
  }

  void set_battery_level(const BatteryVoltage::Level level)
  {
    m_battery_level = level;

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
    flush();
  }

  void set_remote_is_connected(const bool v = true)
  {
     m_is_remote_connected = v;
     loop(/*force*/ true);
  }

  void loop(bool force = false)
  {
    const auto now = millis();

    const auto elapsed = now - m_last;
    if (!force && elapsed < 200) { return; }
    m_last = now;

    if (elapsed >= 200) { ++m_phase; }

    byte grb = 0b000;
    if (m_battery_level == BatteryVoltage::Critical) {
        switch (m_phase % 10) {
        case 0: grb = 0b010; break;
        case 1: grb = 0b000; break;
        case 2: grb = 0b010; break;
        case 3: grb = 0b000; break;
        case 4: grb = 0b010; break;
        case 5:
        case 6:
        case 7:
        case 8:
        case 9: grb = 0b000; break;
        }
    }
    else if (!m_is_remote_connected) {
        switch (m_phase % 10) {
        case 0: grb = 0b000; break;
        case 1: grb = 0b110; break;
        case 2: grb = 0b000; break;
        case 3: grb = 0b110; break;
        case 4: grb = 0b000; break;
        case 5:
        case 6:
        case 7:
        case 8:
        case 9:
            grb = get_batter_level_grb();
        }
    }
    else {
      grb = get_batter_level_grb();
    }
    m_state = grb << 5 | m_state & 0b00011111;
    flush();
  }

private:
  void flush() {
    digitalWrite(LATCH, LOW);
    shiftOut(DATA, CLOCK, MSBFIRST, m_state);
    digitalWrite(LATCH, HIGH);
    LOG("LED:");
    LOGn(m_state, BIN);
  }

  byte get_batter_level_grb() const {
    switch(m_battery_level) {
    default:
    case BatteryVoltage::Unknown:
      return 0b000; // ~black
    case BatteryVoltage::Full:
      return 0b100; // Green
    case BatteryVoltage::Good:
      return 0b101; // Green + Blue
    case BatteryVoltage::Medium:
      return 0b001; //  Blue
    case BatteryVoltage::Low:
      return 0b011; //  Red + Blue
    case BatteryVoltage::Empty:
      return 0b010; //  Red
    case BatteryVoltage::Critical:
      return 0b000;  // blinking red
    }
  }

private:
  BatteryVoltage::Level m_last_level {-1};
  //               GRB
  byte m_state = 0b00000000;
  unsigned long m_last = 0;
  uint8_t m_phase = 0;

  bool m_is_remote_connected = false;
  BatteryVoltage::Level m_battery_level {BatteryVoltage::Unknown};
};
