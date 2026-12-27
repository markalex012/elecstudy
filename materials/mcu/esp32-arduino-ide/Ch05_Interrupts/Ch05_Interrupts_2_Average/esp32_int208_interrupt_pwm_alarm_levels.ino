const int buttonPin=13, buzzerPin=27; volatile bool nextLevel=false; int freqTable[]={0,700,1200,1800}; int levelValue=0;
void IRAM_ATTR onPress(){ nextLevel=true; }
void setup(){ pinMode(buttonPin,INPUT_PULLUP); attachInterrupt(digitalPinToInterrupt(buttonPin), onPress, FALLING); }
void loop(){ if(nextLevel){ nextLevel=false; levelValue=(levelValue+1)%4; delay(180);} if(freqTable[levelValue]>0) tone(buzzerPin,freqTable[levelValue],120); delay(150); }
