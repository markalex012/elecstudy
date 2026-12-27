const int buttonPin=13; volatile bool eventFlag=false; volatile unsigned long eventTime=0;
void IRAM_ATTR onEvent(){ eventFlag=true; eventTime=millis(); }
void setup(){ Serial.begin(115200); pinMode(buttonPin,INPUT_PULLUP); attachInterrupt(digitalPinToInterrupt(buttonPin), onEvent, FALLING); }
void loop(){ if(eventFlag){ noInterrupts(); unsigned long copyTime=eventTime; eventFlag=false; interrupts(); Serial.print("Event at "); Serial.println(copyTime); delay(180);} }
