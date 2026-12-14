// LED test on the Feather ESP32 V2: blue and red light up
// Blue + -> GPIO33, Red + -> GPIO27, all - -> GND
const int PIN_BLUE = 33;
const int PIN_RED  = 27;

void setup() {
  Serial.begin(115200);
  pinMode(PIN_BLUE, OUTPUT);
  pinMode(PIN_RED, OUTPUT);
  digitalWrite(PIN_BLUE, HIGH);
  digitalWrite(PIN_RED, HIGH);
}

void loop() {
  Serial.printf("Blue (GPIO33)=%d  Red (GPIO27)=%d\n", digitalRead(PIN_BLUE), digitalRead(PIN_RED));
  delay(1000);
}
