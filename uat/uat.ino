#define INA226_MINIMAL_SHUNT_OHM 0.0000001 // disable minimal shunt check
#define printdebug

#include "INA226.h"

#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <Wire.h>

#define SCREEN_WIDTH 128 // OLED display width, in pixels
#define SCREEN_HEIGHT 32 // OLED display height, in pixels

#define I2C_SDA 1
#define I2C_SCL 2

#define DIVIDER_PIN 3


static const double R1 = 30000.0;
static const double R2 = 7500.0;

static const float R_sh1 = 0.1; // embedded
static const float R_sh2 = 0.00075; // external

INA226 ina226(0x40);
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);

void setup() {
  Serial.begin(115200);
  delay(1000);
  Serial.println("Hello World !!");

  analogSetAttenuation(ADC_11db);
  analogReadResolution(12);

  Wire.begin(I2C_SDA, I2C_SCL);
  // Initialize with I2C address 0x3C or 0x3D
  if(!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    Serial.println("could not connect display. Fix and Reboot");
    for(;;) delay(1000); // Don't proceed, loop forever
  }

  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);

  if (!ina226.begin() ) {
    Serial.println("could't connect. Fix and Reboot");
    display.println("couldn't connect. Fix and Reboot");
    display.display();
    for(;;) delay(1000); // Don't proceed, loop forever
  }

  //if (ina226.configure()) {//(1, 0.0001);
  //if (const auto rc = ina226.setMaxCurrentShunt(0.8/*A*/, 0.1/*Ohm*/, /*normalize*/ true)) {//(1, 0.0001);
  //if (const auto rc = ina226.configure(0.04285714285714286)) {
  //if (const auto rc = ina226.setMaxCurrentShunt(1/*A*/, 0.04285714285714286/*Ohm*/, /*normalize*/ true)) {//(1, 0.0001);

  static const float R_error = 1.375;
  static const float R_shunt = (R_sh1 * R_sh2) / (R_sh1 + R_sh2) / R_error;  // combined

  static const double I_max_mA = 100000.0;
  static const float I_LSB_mA = I_max_mA / (double)(2<<15);
  static const float offset_mA = -4.57764;//-4.57764;
  if (const auto rc = ina226.configure(R_shunt, I_LSB_mA, offset_mA)) {//(1, 0.0001);
    display.printf("Cant colibrate Shunt: 0x%x; %.5f", rc);
    display.display();
    for(;;) delay(1000); // Don't proceed, loop forever
  }
  ina226.setAverage(INA226_4_SAMPLES);
  ina226.setBusVoltageConversionTime(INA226_1100_us);
  ina226.setModeShuntBusTrigger();
  //ina226.shutDown();
}

void loop() {
  static const int N = 30;
  long long raw = 0;
  for (int i = 0; i < N; ++i) {
    raw += analogReadMilliVolts(DIVIDER_PIN);
    delay(2);
  }

  raw /= N;

  //double vOUT = (raw * 3.3 / 4096.0); // Approx voltage
  //double vIN = raw /1000.0 / (R2/(R1+R2));
  //Serial.printf("V:%dmV;\n", raw * 5);
  static unsigned char s_iteration = 0;
  if (s_iteration++ % 20 == 0) {
    Serial.println("\nBUS\tSHUNT\tCURRENT\tPOWER\tBATT");
  }

  ina226.setModeShuntBusTrigger();
  while (!ina226.isConversionReady()) { delay(1); }
  const auto s_V_bus = ina226.getBusVoltage();
  const auto s_V_shunt_uV = ina226.getShuntVoltage_uV();
  const auto s_I_mA = ina226.getCurrent_mA();
  const auto s_P_mW = ina226.getPower_mW();
  //ina226.shutDown();

  Serial.print(s_V_bus, 3);
  Serial.print("\t");
  Serial.print(s_V_shunt_uV, 3);
  Serial.print("\t");
  Serial.print(s_I_mA, 5);
  Serial.print("\t");
  Serial.print(s_P_mW, 3);
  Serial.print("\t");
  Serial.print(raw * 5);
  Serial.println();

  display.clearDisplay();
  display.setCursor(0,0);

  switch (s_iteration % 5) {
  case 0:
  case 1:
  case 2:
  case 3:
  case 4:
    //display.printf("%d\n", s_iteration );
    //display.printf("Battery: %5dmV\n", raw * 5);
    display.printf("Bus[%3d] %6.3fV\n",s_iteration,  s_V_bus);
    display.printf("Shunt:   %6.3fuV\n", s_V_shunt_uV);
    display.printf("Current: %6.3fmA\n", s_I_mA);
    display.printf("Power:   %6.3fmW\n", s_P_mW);
    break;
  }

  //int16_t val = _readRegister(INA226_SHUNT_VOLTAGE);

  display.display();

  delay(250);
}
