const int buttonA = 13, buttonB = 14, ledA = 2, ledB = 4; volatile bool aFlag = false, bFlag = false;
void IRAM_ATTR onA(){ aFlag = true; } void IRAM_ATTR onB(){ bFlag = true; }
void setup(){ pinMode(buttonA, INPUT_PULLUP); pinMode(buttonB, INPUT_PULLUP); pinMode(ledA, OUTPUT); pinMode(ledB, OUTPUT); attachInterrupt(digitalPinToInterrupt(buttonA), onA, FALLING); attachInterrupt(digitalPinToInterrupt(buttonB), onB, FALLING); }
void loop(){ if(aFlag){ aFlag=false; digitalWrite(ledA,!digitalRead(ledA)); delay(180);} if(bFlag){ bFlag=false; digitalWrite(ledB,!digitalRead(ledB)); delay(180);} }
