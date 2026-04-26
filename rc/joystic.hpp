#pragma once

#include <Adafruit_ADS1X15.h>


struct IJoysticHandler
{
    virtual void handle_y_change(int16_t speed) = 0;
    virtual void handle_x_change(int16_t speed) = 0;
    //virtual void handle_button(bool is_pressed) = 0;
};

class Joystic {
public:
  static bool setup(Adafruit_ADS1115 & adc)
  {
    if (!adc.begin()) {
      return false;
    }
    adc.setGain(GAIN_ONE);
    adc.setDataRate(RATE_ADS1115_128SPS);
    delay(500);
    return true;
  }

};

template<uint8_t VRX, uint8_t VRY, uint16_t MAP_LOW = 0, uint16_t MAP_HIGH = 255>
class JoysticT : public Joystic
{
  static constexpr bool DEBUG = true;
  using self = JoysticT<VRX, VRY, MAP_LOW, MAP_HIGH>;

  static constexpr float ALPHA = 0.2;

public:
  static constexpr auto vrx = VRX;
  static constexpr auto vry = VRY;

public:
  JoysticT(Adafruit_ADS1115 & adc)
    : m_adc(adc)
  {}

  void begin(IJoysticHandler & rc) {
    m_rc = &rc;
  }

  void loop() {
    if (!m_rc) return;

    const int16_t x = map_filter_x();
    if (m_last_x != x) {
      m_last_x = x;
      m_rc->handle_x_change(x);
    }

    const int16_t y = map_y();
    //const int16_t y = map_filter_y();
    if (m_last_y != y) {
      m_last_y = y;
      m_rc->handle_y_change(y);
    }
  }

  //auto offsetX() const { return raw(VRX) - m_x_offset; }
  //auto offsetY() const { return raw(VRY) - m_y_offset; }
  int16_t map_filter_x() { return map_x(filter_x()); }
  int16_t map_filter_y() { return map_y(filter_y()); }

  int16_t raw_x() const { return raw(VRX); }
  int16_t raw_y() const { return raw(VRY); }

  int16_t map_x() const { return map_(raw_x(), m_x_offset, m_x_min, m_x_max); }
  int16_t map_x(const int16_t raw) const { return map_(raw, m_x_offset, m_x_min, m_x_max); }

  int16_t map_y() const { return map_(raw_y(), m_y_offset, m_y_min, m_y_max); }
  int16_t map_y(const int16_t raw) const { return map_(raw, m_y_offset, m_y_min, m_y_max); }


  int16_t filter_x() { return filter(VRX, raw_x()); }
  int16_t filter_x(const int16_t raw) { return filter(VRX, raw); }

  int16_t filter_y() { return filter(VRY, raw_y()); }
  int16_t filter_y(const int16_t raw) { return filter(VRY, raw); }

  void calibrate_offset()
  {
    m_x_offset = calibrate_offset<VRX>();
    m_y_offset = calibrate_offset<VRY>();
    if (DEBUG) {
      Serial.print("\n resulitng offsets:  ");
      Serial.print(m_x_offset);
      Serial.print(", ");
      Serial.print(m_y_offset);
      Serial.println(";");
    }
  }

  void calibrate_min_max()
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
          const int16_t raw,
          const uint16_t offset,
          const int16_t min,
          const int16_t max) const
  {
    const int16_t v = raw - offset;
    if (v > 0) {
      if (v < 30) return 0;
      if (v > max) return MAP_HIGH;
      const auto result = map(v, 30, max, MAP_LOW, MAP_HIGH);
      return abs(MAP_HIGH - result) < 30 ? MAP_HIGH : result;
    }
    if (v > -30) return 0;
    if (v < min) return -MAP_HIGH;

    const auto result = map(v, min, -30, -MAP_HIGH, -MAP_LOW);
    return abs(-MAP_HIGH - result) < 30 ? -MAP_HIGH : result;
  }

  int16_t raw(const uint8_t vr) const
  {
      return m_adc.readADC_SingleEnded(vr);
  }

  int16_t filter(const uint8_t vr, const int16_t raw)
  {
    m_filtered_value[vr] = m_filtered_value[vr] * (1.0 - ALPHA) + (raw * ALPHA);
    return round(m_filtered_value[vr]);
  }

  float volt(const uint8_t vr) const
  {
      const auto v = m_adc.readADC_SingleEnded(vr);
      return m_adc.computeVolts(v);
  }


  template<uint8_t VR>
  uint16_t calibrate_offset()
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
  IJoysticHandler * m_rc;

  int16_t m_last_x {0};
  int16_t m_last_y {0};

  float m_filtered_value[4] = {0};

  unsigned short m_x_offset {}, m_y_offset {};
  short m_x_min {}, m_x_max {};
  short m_y_min {}, m_y_max {};
};
