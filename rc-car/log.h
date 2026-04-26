#pragma once

#define LOG(msg, ...) if (DEBUG) { Serial.print(msg, ##__VA_ARGS__); }
#define LOGn(msg, ...) if (DEBUG) { Serial.println(msg, ##__VA_ARGS__); Serial.flush(); }


