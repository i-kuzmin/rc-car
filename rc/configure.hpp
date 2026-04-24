#pragma once

#include <Preferences.h>

class Configure
{
  static constexpr bool DEBUG = true;

public:
  template<typename J>
  bool setup(J & j) {
    m_prefs.begin("rc", /*read only*/true);
    j.x_offset(get("off", j.vrx));
    j.y_offset(get("off", j.vry));
    j.x_min(get("min", j.vrx));
    j.y_min(get("min", j.vry));
    j.x_max(get("max", j.vrx));
    j.y_max(get("max", j.vry));
    m_prefs.end();

    return
      j.y_max() && j.x_max() &&
      j.y_min() && j.x_min() &&
      j.x_offset() && j.y_offset();
  }

  template<typename J>
  void callibrate(J& j) {
    if (DEBUG) {
      Serial.print("Getting offset. (don't touch stick)");
    }
    j.callibrate_offset();

    if (DEBUG) {
      Serial.print("Getting min-max. (circly around stick)");
    }
    j.callibrate_min_max();

    m_prefs.begin("rc", /*read only*/false);
    set("off", j.vrx, j.x_offset());
    set("off", j.vry, j.y_offset());
    set("min", j.vrx, j.x_min());
    set("min", j.vry, j.y_min());
    set("max", j.vrx, j.x_max());
    set("max", j.vry, j.y_max());
    m_prefs.end();
  }

  int get(const char key[3], const uint8_t VR) const {
    char name[] = "X:YYY";
    name[0] = VR + '0';
    name[2] = key[0];
    name[3] = key[1];
    name[4] = key[2];

    if (!m_prefs.isKey(name)) {
      if (DEBUG) {
        Serial.print("Is not set: ");
        Serial.println(name);
      }
      return 0;
    }
    const auto value = m_prefs.getInt(name);

    if (DEBUG) {
      Serial.print(name);
      Serial.print(" => ");
      Serial.println(value);
    }

    return value;
  }

  void set(const char key[3], const uint8_t VR, const int value) const {
    char name[] = "X:YYY";
    name[0] = VR + '0';
    name[2] = key[0];
    name[3] = key[1];
    name[4] = key[2];

    m_prefs.putInt(name, value);

    if (DEBUG) {
      Serial.print(value);
      Serial.print(" => ");
      Serial.println(name);
    }
  }

private:
  mutable Preferences m_prefs;
};
