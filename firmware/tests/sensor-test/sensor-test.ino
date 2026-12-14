// Test sketch: moisture sensor on the Feather ESP32 V2
// VCC -> GPIO32 (sensor power), SIG -> A2 / GPIO34
const int PIN_POWER = 32;
const int PIN_SIG   = 34;
const int PIN_BLUE  = 33;   // blue LED +
const int PIN_RED   = 27;   // red LED +

void setup() {
  Serial.begin(115200);
  pinMode(PIN_POWER, OUTPUT);
  digitalWrite(PIN_POWER, HIGH);          // always on, for testing only
  pinMode(PIN_BLUE, OUTPUT);
  pinMode(PIN_RED, OUTPUT);
  digitalWrite(PIN_BLUE, HIGH);           // both LEDs on for testing
  digitalWrite(PIN_RED, HIGH);
  analogSetPinAttenuation(PIN_SIG, ADC_11db); // range up to approx. 3.1 V
  delay(300);
  Serial.println("Sensor test started");
}

void loop() {
  uint32_t sum = 0, mv = 0;
  for (int i = 0; i < 16; i++) { sum += analogRead(PIN_SIG); mv += analogReadMilliVolts(PIN_SIG); delay(5); }
  Serial.printf("raw=%4u  voltage=%.3f V\n", sum / 16, mv / 16 / 1000.0);
  delay(1000);
}
