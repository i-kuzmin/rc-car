#pragma once

#define LOG(msg, ...) if (LOGs) { Serial.print(msg, ##__VA_ARGS__); }
#define LOGn(msg, ...) if (LOGs) { Serial.println(msg, ##__VA_ARGS__); Serial.flush(); }


