const int sensorPin = 34;
void setup() { Serial.begin(115200); analogSetPinAttenuation(sensorPin, ADC_11db); }
void loop() {
  long sum = 0;
  for (int i = 0; i < 4; i++) sum += analogRead(sensorPin);
  Serial.println(sum / 4);
  delay(300);
}
