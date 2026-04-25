#pragma once

#define LOG(msg) if (DEBUG) { Serial.print(msg); }
#define LOGn(msg) if (DEBUG) { Serial.println(msg); Serial.flush(); }


