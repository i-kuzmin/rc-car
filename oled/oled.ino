#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

#define SCREEN_WIDTH 128 // OLED display width, in pixels
#define SCREEN_HEIGHT 64 // OLED display height, in pixels
#define I2C_SDA 1
#define I2C_SCL 2

// Declaration for an SSD1306 display connected to I2C (SDA, SCL pins)

//#TwoWire I2C = TwoWire(0);
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);

void setup() {
  Wire.begin(I2C_SDA, I2C_SCL);
  // Initialize with I2C address 0x3C or 0x3D
  if(!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    for(;;); // Don't proceed, loop forever
  }
  
  display.clearDisplay();
  display.setTextSize(2);
  display.setTextColor(SSD1306_WHITE);
  display.setCursor(2,2);
  display.println("Hello,\nWorld!\n0123456789abcdefghijklmnopqrst\nfour\nfive");
  display.display();
}

void loop() {
  // Nothing here
}
