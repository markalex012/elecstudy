const int sensorPin = 34, ledPin = 2;
void setup() { analogSetPinAttenuation(sensorPin, ADC_11db); ledcSetup(0, 5000, 8); ledcAttachPin(ledPin, 0); }
void loop() { ledcWrite(0, map(analogRead(sensorPin), 0, 4095, 0, 255)); }
