const int sensorPin = 34, buzzerPin = 27;
void setup(){ analogSetPinAttenuation(sensorPin, ADC_11db); }
void loop(){ int freq = map(analogRead(sensorPin), 0, 4095, 200, 2000); tone(buzzerPin, freq, 120); delay(140); }
