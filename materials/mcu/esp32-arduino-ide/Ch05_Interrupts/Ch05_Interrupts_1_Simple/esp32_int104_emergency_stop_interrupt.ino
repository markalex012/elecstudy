const int stopPin = 13, ledPin = 2; volatile bool stopNow = false;
void IRAM_ATTR onStop(){ stopNow = true; }
void setup(){ pinMode(stopPin, INPUT_PULLUP); pinMode(ledPin, OUTPUT); attachInterrupt(digitalPinToInterrupt(stopPin), onStop, FALLING); }
void loop(){ if(stopNow){ digitalWrite(ledPin, LOW); while(true){} } digitalWrite(ledPin,HIGH); delay(150); digitalWrite(ledPin,LOW); delay(150); }
