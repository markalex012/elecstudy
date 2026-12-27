const int sensorPin = 34;
void setup() { Serial.begin(115200); analogSetPinAttenuation(sensorPin, ADC_11db); }
void loop() {
  int value = analogRead(sensorPin);
  float voltage = value * 3.3 / 4095.0;
  Serial.println(voltage, 3);
  delay(400);
}
