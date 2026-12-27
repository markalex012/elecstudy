const int sensorPin=14, ledPin=2;
void setup(){ pinMode(sensorPin, INPUT); pinMode(ledPin, OUTPUT); }
void loop(){ digitalWrite(ledPin, digitalRead(sensorPin)==LOW ? HIGH : LOW); }
