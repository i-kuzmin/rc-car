#pragma once
#include "log.h"

#include <RH_ASK.h>
#include <SPI.h>

class Transmitter {
  static constexpr bool DEBUG = true;
public:
  bool setup() {
    return m_rf_driver.init();
  }

  void loop()
  {
    const auto now = millis();
    const auto elapsed = now - m_last_send;
    if ((m_updated && elapsed < 200)
    || (!m_updated && elapsed < 1000)) {
        return;
    }

    if (m_rf_driver.mode() == RHGenericDriver::RHModeTx)
        return;

    m_last_send = now;
    m_updated = false;

    static byte msg[6] = {0};
    msg[0] = m_left_speed > 0 ? 'L' : 'l';
    msg[1] = abs(m_left_speed) >> 8 & 0xff;
    msg[2] = abs(m_left_speed)      & 0xff;

    msg[3] = m_right_speed > 0 ? 'R' : 'r';
    msg[4] = abs(m_right_speed) >> 8 & 0xff;
    msg[5] = abs(m_right_speed)      & 0xff;

    m_rf_driver.send(msg, sizeof(msg));

    LOG(msg[0], HEX); LOG(' ');
    LOG(msg[1], HEX); LOG(' ');
    LOG(msg[2], HEX); LOG(' ');
    LOG(msg[3], HEX); LOG(' ');
    LOG(msg[4], HEX); LOG(' ');
    LOGn(msg[5], HEX);
  }

  void set_left_speed(int16_t value) {
      m_updated |= value != m_left_speed;
      m_left_speed = value;
  }

  void set_right_speed(int16_t value) {
      m_updated |= value != m_right_speed;
      m_right_speed = value;
  }

private:
  bool m_updated {false};
  int16_t m_left_speed {0};
  int16_t m_right_speed {0};
  long long m_last_send {0};
  RH_ASK m_rf_driver {2000, 20, 21, 0};
};
