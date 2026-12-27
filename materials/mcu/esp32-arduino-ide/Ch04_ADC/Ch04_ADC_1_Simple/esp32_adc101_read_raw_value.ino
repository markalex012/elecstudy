const int sensorPin = 34;
void setup() { Serial.begin(115200); analogSetPinAttenuation(sensorPin, ADC_11db); }
void loop() { Serial.println(analogRead(sensorPin)); delay(300); }
