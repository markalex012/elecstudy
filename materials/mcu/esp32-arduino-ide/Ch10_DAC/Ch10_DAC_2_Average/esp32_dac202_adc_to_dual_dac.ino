const int sensorPin = 34;
void setup() { analogSetPinAttenuation(sensorPin, ADC_11db); }
void loop() { int value = map(analogRead(sensorPin), 0, 4095, 0, 255); dacWrite(25, value); dacWrite(26, 255 - value); }
