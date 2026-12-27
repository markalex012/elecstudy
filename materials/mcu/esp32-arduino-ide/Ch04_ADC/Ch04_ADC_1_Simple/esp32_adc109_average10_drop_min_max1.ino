const int sensorPin = 34;
void setup() { Serial.begin(115200); analogSetPinAttenuation(sensorPin, ADC_11db); }
void loop() {
  long sum = 0; int minValue = 4095; int maxValue = 0;
  for (int i = 0; i < 10; i++) { int value = analogRead(sensorPin); sum += value; if (value < minValue) minValue = value; if (value > maxValue) maxValue = value; }
  Serial.println((sum - minValue - maxValue) / 8);
  delay(300);
}
