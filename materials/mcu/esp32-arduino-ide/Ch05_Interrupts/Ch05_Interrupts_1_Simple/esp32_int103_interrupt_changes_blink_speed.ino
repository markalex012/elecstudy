const int buttonPin = 13, ledPin = 2; volatile bool changeSpeed = false; int delayTime = 200;
void IRAM_ATTR onPress(){ changeSpeed = true; }
void setup(){ pinMode(buttonPin, INPUT_PULLUP); pinMode(ledPin, OUTPUT); attachInterrupt(digitalPinToInterrupt(buttonPin), onPress, FALLING); }
void loop(){ if(changeSpeed){ changeSpeed = false; delayTime += 200; if(delayTime > 1000) delayTime = 200; delay(180); } digitalWrite(ledPin,HIGH); delay(delayTime); digitalWrite(ledPin,LOW); delay(delayTime); }
