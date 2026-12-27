const int sensorPin = 34;
void setup() { Serial.begin(115200); analogSetPinAttenuation(sensorPin, ADC_11db); }
void loop() {
  int value = analogRead(sensorPin);
  int bars = map(value, 0, 4095, 0, 20);
  String line = "";
  for (int i = 0; i < bars; i++) line += "#";
  Serial.print(value); Serial.print(" "); Serial.println(line);
  delay(250);
}
