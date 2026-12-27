const int tiltPin=14, ledPin=2;
void setup(){ pinMode(tiltPin, INPUT_PULLUP); pinMode(ledPin, OUTPUT); Serial.begin(115200); }
void loop(){ bool tilted = digitalRead(tiltPin)==LOW; digitalWrite(ledPin, tilted); if(tilted) Serial.println("Tilt detected"); delay(200); }
