const int buttonPin=13; volatile bool lapFlag=false; unsigned long startTime;
void IRAM_ATTR onLap(){ lapFlag=true; }
void setup(){ Serial.begin(115200); pinMode(buttonPin,INPUT_PULLUP); startTime=millis(); attachInterrupt(digitalPinToInterrupt(buttonPin), onLap, FALLING); }
void loop(){ if(lapFlag){ lapFlag=false; Serial.println(millis()-startTime); delay(180);} }
