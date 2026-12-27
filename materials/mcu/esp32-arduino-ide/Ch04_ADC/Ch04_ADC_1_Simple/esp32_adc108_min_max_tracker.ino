const int sensorPin = 34;
int minValue = 4095;
int maxValue = 0;
void setup() { Serial.begin(115200); analogSetPinAttenuation(sensorPin, ADC_11db); }
void loop() {
  int value = analogRead(sensorPin);
  if (value < minValue) minValue = value;
  if (value > maxValue) maxValue = value;
  Serial.print("Now="); Serial.print(value); Serial.print(" Min="); Serial.print(minValue); Serial.print(" Max="); Serial.println(maxValue);
  delay(250);
}
