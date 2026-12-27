const int sensorPin = 34, ledPin = 2;
void setup() { pinMode(ledPin, OUTPUT); analogSetPinAttenuation(sensorPin, ADC_11db); }
void loop() { digitalWrite(ledPin, analogRead(sensorPin) > 2000 ? HIGH : LOW); }
