#pragma once

#include "events.h"

class SerialIn {
public:
    SerialIn(IEventHandler & eh)
      : m_event_handler(eh)
    {}

    void loop()
    {
      if (Serial.available() > 0) {
        // Läs den första tillgängliga byten
        char c = Serial.read();
        switch (c) {
        case ';':
        case '\n':
          return;
        case 'c':
          if (!Serial.available()) {
              Serial.print("Unexpected command 'c' length");
              return;
          }
          {
            char cc = Serial.read();
            switch(cc) {
            case 'l':
            case 'L':
                return m_event_handler.handle_calibrate_left();
            case 'r':
            case 'R':
                return m_event_handler.handle_calibrate_right();
            default:
                Serial.print("Unknown command 'c");
                Serial.print(cc);
                Serial.print("'");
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
                m_event_handler.handle_throttle_left(c == 'L' ? val : - val);
            }
            else if (c == 'r' || c == 'R') {
                m_event_handler.handle_throttle_right(c == 'R' ? val : - val);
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
    IEventHandler & m_event_handler;
};
