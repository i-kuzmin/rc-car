#pragma once

#include "log.h"

#include <RH_ASK.h>
#include <SPI.h>

class Radio {
  static constexpr bool DEBUG = false;

public:
  struct IEventHandler {
      virtual void handle_left_motor(bool is_forward, uint16_t speed) = 0;
      virtual void handle_right_motor(bool is_forward, uint16_t speed) = 0;
      virtual void handle_remote_lost() = 0;
      virtual void handle_remote_joined() = 0;
  };

public:
  Radio(uint8_t rx_pin, uint8_t tx_pin, uint8_t ptt_pin)
   : m_rf_driver(2000, rx_pin, tx_pin, ptt_pin)
  {}

  void loop() {
    if (!m_rc_car) return;

    byte buf[RH_ASK_MAX_MESSAGE_LEN];
    uint8_t buflen = sizeof(buf);

    const auto now = millis();
    if (m_rf_driver.recv(buf, &buflen)) {
      m_last_msg = now;
      if (!m_is_remote_joined) {
        LOGn("Remote has joined");
        m_is_remote_joined = true;
        m_rc_car->handle_remote_joined();
      }

      print_buffer(buf, buflen);
      short len = buflen;
      for (auto p = buf; len > 0;) {
        const auto consumed = handle_command(p, len);
        if (!consumed) {
          LOG("Can't handle command(skip the rest): ");
          print_buffer(p, len);
          return;
        }
        LOG("consumed: ");
        LOGn(consumed);
        p += consumed;
        len -= consumed;
      }
    }
    else if (m_is_remote_joined && now - m_last_msg > 2000) {
      LOGn("Remote has lost");
      m_is_remote_joined = false;
      m_rc_car->handle_remote_lost();
    }
  }

  bool begin(IEventHandler & rc_car) {
    if (!m_rf_driver.init()) return false;
    m_rc_car = & rc_car;
    delay(200);
    return true;
  }


private:
  uint16_t read_value(uint8_t * p) { return p[0] << 8 | p[1]; }

  size_t handle_command(byte * p, size_t len)
  {
    if (len < 1) return 0; //sanity

    switch(auto cmd = p[0]) {
    case 'z':
    case 'Z':
      LOG('.');
      return 1;

    case 't':
      if (len < 3) return 0;
      //moveServo(read_value(token + 1));
      return 3;

    case 'L':
    case 'l':
      if (len < 3) return 0;
      {
        const auto value = read_value(p + 1);
        LOG(cmd); LOG(" -> "); LOGn(value);
        m_rc_car->handle_left_motor(/*forward*/ cmd == 'l' ? true : false, value);
      }
      return 3;

    case 'R':
    case 'r':
      if (len < 3) return 0;
      {
        const auto value = read_value(p + 1);
        LOG(cmd); LOG(" -> "); LOGn(value);
        m_rc_car->handle_right_motor(/*forward*/ cmd == 'r' ? true : false, value);
      }
      return 3;
    default:
      return 0;
    }
  }
  void print_buffer(const uint8_t * const buffer, const int8_t size)
  {
    if (!DEBUG) {
      return;
    }

    for (size_t i = 0; i < size; i++) {
      if (buffer[i] < 0x10) {
        Serial.print('0');
      }
      Serial.print(buffer[i], HEX);
      Serial.print(' ');
    }
    Serial.print('\n');
    Serial.flush();
  }

private:
  RH_ASK m_rf_driver;
  IEventHandler * m_rc_car {nullptr};
  long long m_last_msg {0};
  bool m_is_remote_joined {false};
};
