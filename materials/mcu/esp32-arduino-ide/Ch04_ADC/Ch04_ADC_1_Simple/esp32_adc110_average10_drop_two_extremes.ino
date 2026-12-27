const int sensorPin = 34;
void setup() { Serial.begin(115200); analogSetPinAttenuation(sensorPin, ADC_11db); }
void loop() {
  int values[10];
  for (int i = 0; i < 10; i++) values[i] = analogRead(sensorPin);
  for (int i = 0; i < 9; i++) for (int j = i + 1; j < 10; j++) if (values[j] < values[i]) { int t = values[i]; values[i] = values[j]; values[j] = t; }
  long sum = 0;
  for (int i = 1; i < 9; i++) sum += values[i];
  Serial.println(sum / 8);
  delay(300);
}
