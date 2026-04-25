#pragma once
#include "log.h"

#include <TinyRF_TX.h>

class Transmitter {
  static constexpr bool DEBUG = false;
public:
  void setup() {
    setupTransmitter();
  }

  void loop()
  {
    auto now = millis();
    if (now - m_last_send < 100) return;

    m_last_send = now;

    byte msg[6];
    msg[0] = m_left_speed > 0 ? 'L' : 'l';
    msg[1] = abs(m_left_speed) >> 8 & 0xff;
    msg[2] = abs(m_left_speed)      & 0xff;

    msg[3] = m_right_speed > 0 ? 'R' : 'r';
    msg[4] = abs(m_right_speed) >> 8 & 0xff;
    msg[5] = abs(m_right_speed)      & 0xff;
    send(msg, 6);

    LOG('.');
  }

  void set_left_speed(int16_t value) {
      m_left_speed = value;
  }

  void set_right_speed(int16_t value) {
      m_right_speed = value;
  }

private:
  int16_t m_left_speed {0};
  int16_t m_right_speed {0};
  long long m_last_send {0};
};
