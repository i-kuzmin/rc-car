#pragma once

#include <Adafruit_ADS1X15.h>

class Joystic {
public:
  static bool setup(Adafruit_ADS1115 & adc)
  {
    if (!adc.begin()) {
      return false;
    }
    adc.setGain(GAIN_ONE);
    return true;
  }

};

template<uint8_t VRX, uint8_t VRY, uint16_t MAP_LOW = 0, uint16_t MAP_HIGH = 255>
class JoysticT : public Joystic
{
  static constexpr bool DEBUG = true;
  using self = JoysticT<VRX, VRY, MAP_LOW, MAP_HIGH>;

public:
  static constexpr auto vrx = VRX;
  static constexpr auto vry = VRY;

public:
  JoysticT(Adafruit_ADS1115 & adc)
    : m_adc(adc)
  {}

  auto mapX() const { return map_(VRX, m_x_offset, m_x_min, m_x_max); }
  auto mapY() const { return map_(VRY, m_y_offset, m_y_min, m_y_max); }

  auto rawX() const { return raw_(VRX, m_x_offset); }
  auto rawY() const { return raw_(VRY, m_y_offset); }


  void callibrate_offset()
  {
    m_x_offset = callibrate_offset<VRX>();
    m_y_offset = callibrate_offset<VRY>();
    if (DEBUG) {
      Serial.print("\n resulitng offsets:  ");
      Serial.print(m_x_offset);
      Serial.print(", ");
      Serial.print(m_y_offset);
      Serial.println(";");
    }
  }

  void callibrate_min_max()
  {
    m_x_min = 0; m_x_max = 0;
    m_y_min = 0; m_y_max = 0;

    short last_x_min = 0, last_x_max = 0,
          last_y_min = 0, last_y_max = 0;

    long long start = millis(), now;
    do {
      const int16_t v_x = m_adc.readADC_SingleEnded(VRX) - m_x_offset;
      const int16_t v_y = m_adc.readADC_SingleEnded(VRY) - m_y_offset;
      m_x_min = min(m_x_min, v_x);
      m_x_max = max(m_x_max, v_x);
      m_y_min = min(m_y_min, v_y);
      m_y_max = max(m_y_max, v_y);
      now = millis();

      if (DEBUG && (last_x_min != m_x_min || last_x_max != m_x_max
                || last_y_min != m_y_min || last_y_max != m_y_max)) {
        last_x_min = m_x_min;
        last_x_max = m_x_max;
        last_y_min = m_y_min;
        last_y_max = m_y_max;

        Serial.print("[");
        Serial.print(m_x_min);
        Serial.print(",");
        Serial.print(m_x_max);
        Serial.print("] [");
        Serial.print(m_y_min);
        Serial.print(",");
        Serial.print(m_y_max);
        Serial.println("]");
      }
    } while(now - start < 10000); /*10sec*/

    if (DEBUG) {
      Serial.print("\n resulting mix/max:  x[");
      Serial.print(m_x_min);
      Serial.print(", ");
      Serial.print(m_x_max);
      Serial.print("]; y[");
      Serial.print(m_y_min);
      Serial.print(", ");
      Serial.print(m_y_max);
      Serial.println("]");
    }
  }

  auto x_offset() const { return m_x_offset; }
  auto y_offset() const { return m_y_offset; }
  auto x_min() const { return m_x_min; }
  auto y_min() const { return m_y_min; }
  auto x_max() const { return m_x_max; }
  auto y_max() const { return m_y_max; }

  self & x_offset(const unsigned short v) { m_x_offset = v; return *this; }
  self & y_offset(const unsigned short v) { m_y_offset = v; return *this; }
  self & x_min(const short v) { m_x_min = v; return *this; }
  self & y_min(const short v) { m_y_min = v; return *this; }
  self & x_max(const short v) { m_x_max = v; return *this; }
  self & y_max(const short v) { m_y_max = v; return *this; }

private:
  int16_t map_(
          const uint8_t vrx,
          const uint16_t offset,
          const int16_t min,
          const int16_t max) const
  {
    const int16_t v = m_adc.readADC_SingleEnded(vrx) - offset;
    if (v > 0) {
      if (v < 12) {
        return 0;
      }
      return map(v, 10, max, MAP_LOW, MAP_HIGH);
    }
    if (v > -12) {
        return 0;
    }
    return map(v, min, -10, -MAP_HIGH, -MAP_LOW);
  }

  int16_t raw_(const uint8_t vrx, const uint16_t offset) const
  {
    return m_adc.readADC_SingleEnded(vrx) - offset;
  }

  template<uint8_t VR>
  uint16_t callibrate_offset()
  {
    long last = 0;
    long value = 0;
    do {
      delay(50);
      last = value;
      value = m_adc.readADC_SingleEnded(VR);
    } while(abs(last - value) > 50);

    return value;
  }


private:
  Adafruit_ADS1115 & m_adc;

  unsigned short m_x_offset {}, m_y_offset {};
  short m_x_min {}, m_x_max {};
  short m_y_min {}, m_y_max {};
};
