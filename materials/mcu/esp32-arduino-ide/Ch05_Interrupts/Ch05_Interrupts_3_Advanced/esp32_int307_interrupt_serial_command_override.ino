const int buttonPin=13; volatile bool overrideFlag=false; int modeValue=0;
void IRAM_ATTR onPress(){ overrideFlag=true; }
void setup(){ Serial.begin(115200); pinMode(buttonPin,INPUT_PULLUP); attachInterrupt(digitalPinToInterrupt(buttonPin), onPress, FALLING); }
void loop(){ if(Serial.available()) modeValue = Serial.parseInt(); if(overrideFlag){ overrideFlag=false; modeValue=99; } Serial.println(modeValue); delay(300); }
