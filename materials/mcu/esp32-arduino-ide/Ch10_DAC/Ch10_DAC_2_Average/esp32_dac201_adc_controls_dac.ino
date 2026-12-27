const int sensorPin = 34;
void setup() { analogSetPinAttenuation(sensorPin, ADC_11db); }
void loop() { dacWrite(25, map(analogRead(sensorPin), 0, 4095, 0, 255)); }
