//jjkk#include <Adafruit_NeoPixel.h>

#include <TinyRF_TX.h>

void setup()
{
    Serial.begin(11520);	  // Debugging only
                            //
    Serial.println("Initialized!");
    setupTransmitter();
}

void loop()
{

  if (Serial.available() > 0) {
    // Läs den första tillgängliga byten
    char c = Serial.read();
    switch (c) {
    case ';':
    case '\n':
      return;
    case 's':
    case 'S':
      {
        byte buf[1];
        buf[0] = byte(c);
        send(buf, 1);
        Serial.println(c);
      }
      break;
    case 't':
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
      send(buf, 3);
      Serial.print(c);
      Serial.println((unsigned int) val);
      return;
    }
    default:
      Serial.print("Unknwown ");
      Serial.println(c);
    }
  }

  send((byte*)"z", 1);
  Serial.println("z");
  delay(1000);
}
