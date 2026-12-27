const int pirPin=14, ledPin=2;
void setup(){ pinMode(pirPin, INPUT); pinMode(ledPin, OUTPUT); Serial.begin(115200); }
void loop(){ int motion=digitalRead(pirPin); digitalWrite(ledPin,motion); if(motion) Serial.println("Motion!"); delay(200); }
