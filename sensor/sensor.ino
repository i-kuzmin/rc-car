#define DIVIDER_PIN 3
#define GATE_PIN 5

static const double R1 = 30000.0;
static const double R2 = 7500.0;

#define uS_TO_S_FACTOR 1000000ULL  // Conversion factor for micro seconds to seconds
#define TIME_TO_SLEEP  5           // Time ESP32 will go to sleep (in seconds)

RTC_DATA_ATTR int bootCount = 0;

void setup() {
  Serial.begin(115200);
  pinMode(GATE_PIN, OUTPUT);

  analogSetAttenuation(ADC_11db);
  analogReadResolution(12);

   ++bootCount;
  Serial.println("Boot number: " + String(bootCount));

}

long read_devider()
{
  static const int N = 30;
  long long raw = 0;
  for (int i = 0; i < N; ++i) {
    raw += analogReadMilliVolts(DIVIDER_PIN);
    delay(2);
  }
  return raw * 5 / N - 24;
}

static int s_gate = 0;
static int s_iteration = 0;

void loop() {

  const auto v = read_devider();

  Serial.printf("V:%.2fV\t(G:%d)\n", v/1000.0, s_gate);

  if (0 == (s_iteration++ % 2)) {
    if (!s_gate) {
      s_gate = 1;
      digitalWrite(GATE_PIN, HIGH);
    }
    else {
      s_gate = 0;
      digitalWrite(GATE_PIN, LOW);
    }
  }

  delay(1000);

  if (0 == (s_iteration % 10)) {
    digitalWrite(GATE_PIN, LOW);
    esp_sleep_enable_timer_wakeup(TIME_TO_SLEEP * uS_TO_S_FACTOR);
    esp_deep_sleep_start();
  }
}
