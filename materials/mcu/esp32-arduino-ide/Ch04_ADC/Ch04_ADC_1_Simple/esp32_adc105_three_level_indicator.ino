const int sensorPin = 34;
const int leds[] = {2, 4, 5};
void setup() { analogSetPinAttenuation(sensorPin, ADC_11db); for (int i = 0; i < 3; i++) pinMode(leds[i], OUTPUT); }
void loop() {
  int value = analogRead(sensorPin);
  digitalWrite(leds[0], value > 1000); digitalWrite(leds[1], value > 2200); digitalWrite(leds[2], value > 3200);
}
