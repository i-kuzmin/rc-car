#pragma once

#include "events.h"

#define RETURN_IF_NO_DATA(N, MSG) \
  if (Serial.available() < N) {\
    Serial.println(MSG);  \
    return; \ 
  }

class SerialIn {
public:
    void begin(IEventHandler & rc)
    {
      m_rc = &rc;
    }

    void loop()
    {
      if (m_rc == nullptr) return;

      if (Serial.available() > 0) {
        // Läs den första tillgängliga byten
        char c = Serial.read();
        switch (c) {
        case ';':
        case '\n':
          return;
        case 'c':
          RETURN_IF_NO_DATA(1, "Unexpected command 'c' length");
          {
            char cc = Serial.read();
            switch(cc) {
            case 'l':
            case 'L':
                return m_rc->handle_calibrate_left();
            case 'r':
            case 'R':
              return m_rc->handle_calibrate_right();
            default:
              Serial.print("Unknown command 'c");
              Serial.print(cc);
              Serial.print("'");
              return;
            }
          }
        case 's': //  show
          RETURN_IF_NO_DATA(3, "Unexpected command 's' length");
          {
              char c2 = Serial.read();
              char c3 = Serial.read();
              char c4 = Serial.read();
              if      (c2 == 'l' && (c3 == 'l' || c3 == 'L') && (c4 == 'x' || c4 == 'X')) {
                return m_rc->handle_show_left_x_limits();
              }
              else if (c2 == 'l' && (c3 == 'l' || c3 == 'L') && (c4 == 'y' || c4 == 'Y')) {
                return m_rc->handle_show_left_y_limits();
              }
              else if (c2 == 'l' && (c3 == 'r' || c3 == 'R') && (c4 == 'x' || c4 == 'X')) {
                return m_rc->handle_show_right_x_limits();
              }
              else if (c2 == 'l' && (c3 == 'r' || c3 == 'R') && (c4 == 'y' || c4 == 'Y')) {
                return m_rc->handle_show_right_y_limits();
              }
              else {
                Serial.println("Unknown command...");
                return;
              }
          }

        //case 's':
        //case 'S':
        //  {
        //      byte buf[1];
        //      buf[0] = byte(c);
        //      //send(buf, 1);
        //      Serial.println(c);
        //  }
        //  break;
        //case 't':
        case 'l':
        case 'L':
        case 'r':
        case 'R':
          {
            uint16_t val = 0;
            while (Serial.available() > 0) {
                char d = Serial.read();
                if (d >= '0' && d <= '9') {
                    val *= 10;
                    val += d - '0';
                } else {
                    break;
                }
            }
            byte buf[3];
            buf[0] = byte(c);
            buf[1] = val >> 8;
            buf[2] = val & 0xff;
            if (c == 'l' || c == 'L') {
                m_rc->handle_throttle_left(c == 'L' ? val : - val);
            }
            else if (c == 'r' || c == 'R') {
                m_rc->handle_throttle_right(c == 'R' ? val : - val);
            }
            return;
          }
        default:
          Serial.print("Unknwown ");
          Serial.println(c);
        }
      }
    }

private:
    IEventHandler * m_rc {nullptr};
};
