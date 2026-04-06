#include <Adafruit_NeoPixel.h>

#include <RH_ASK.h>
#include <SPI.h> // Not actually used but needed to compile


constexpr uint8_t LED_PIN = 8;
constexpr uint8_t NUM_LEDS = 1;
Adafruit_NeoPixel rgbLed(NUM_LEDS, LED_PIN, NEO_GRB + NEO_KHZ800);
struct RGB {
    uint8_t r, g, b;
};

void setColor(const RGB& color, uint8_t brightness = 10) {
    uint16_t scale = (uint16_t)brightness * 255 / 100;
    uint8_t r = (uint8_t)(((uint16_t)color.r * scale) / 255);
    uint8_t g = (uint8_t)(((uint16_t)color.g * scale) / 255);
    uint8_t b = (uint8_t)(((uint16_t)color.b * scale) / 255);
    rgbLed.setPixelColor(0, rgbLed.Color(r, g, b));
    rgbLed.show();
}

RH_ASK driver(2000, 2, 4);

constexpr RGB COLOR_GREEN = {255, 0, 00};

void setup()
{
    Serial.begin(11520);	  // Debugging only
                            //
    setColor(COLOR_GREEN); // 50% brightness
    if (!driver.init())
         Serial.println("init failed");

    Serial.println("Initialized!");
}

void loop()
{
    const char *msg = "Hello World!";
    driver.send((uint8_t *)msg, strlen(msg));
    driver.waitPacketSent();
    Serial.println(".");
    delay(1000);
}
