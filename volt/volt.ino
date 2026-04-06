static const double R1 = 30000.0;
static const double R2 = 7500.0;

void setup()
{
    Serial.begin(115200);

    analogSetAttenuation(ADC_11db);
    analogReadResolution(12);

   // analogSetAttenuation(ADC_0db);
   // analogReadResolution(11);
}

//int adc2mvolt(unsigned int adc)
//{
// Whereas ADC0V is the value of the ADC without any input (for me, it was 47) and VOLT_MAX the voltage when the ADC shows 2047.
//  map(pwm, ADC0V, 2047, 0, VOLT_MAX);
//}

void loop()
{
  static const int N = 10;
  long long raw = 0;
  for (int i = 0; i < N; ++i) {
    //raw += analogReadMilliVolts(3);
    raw += analogReadMilliVolts(3);
    //raw += analogRead(3);
    delay(2);
  }

  raw /= N;

  //double vOUT = (raw * 3.3 / 4096.0); // Approx voltage
  //double vIN = raw /1000.0 / (R2/(R1+R2));
  Serial.printf("V:%dmV;\n", raw * 5);
  delay(1000);
}
