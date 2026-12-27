const int sensorPin = 34; const int leds[] = {2,4,5,18,19};
void setup() { analogSetPinAttenuation(sensorPin, ADC_11db); for (int i=0;i<5;i++) pinMode(leds[i], OUTPUT); }
void loop() { int level = map(analogRead(sensorPin), 0, 4095, 0, 5); for (int i=0;i<5;i++) digitalWrite(leds[i], i < level); }
