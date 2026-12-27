const int sensorPin = 34, ledPin = 2;
void setup() { pinMode(ledPin, OUTPUT); analogSetPinAttenuation(sensorPin, ADC_11db); }
void loop() { int d = map(analogRead(sensorPin), 0, 4095, 50, 1000); digitalWrite(ledPin, HIGH); delay(d); digitalWrite(ledPin, LOW); delay(d); }
