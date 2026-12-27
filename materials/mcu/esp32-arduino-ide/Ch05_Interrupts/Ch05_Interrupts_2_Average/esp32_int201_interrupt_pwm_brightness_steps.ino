const int buttonPin=13, ledPin=2; volatile bool nextLevel=false; int levels[]={20,80,150,255}; int indexValue=0;
void IRAM_ATTR onPress(){ nextLevel=true; }
void setup(){ pinMode(buttonPin,INPUT_PULLUP); ledcSetup(0,5000,8); ledcAttachPin(ledPin,0); attachInterrupt(digitalPinToInterrupt(buttonPin), onPress, FALLING); }
void loop(){ if(nextLevel){ nextLevel=false; indexValue=(indexValue+1)%4; ledcWrite(0,levels[indexValue]); delay(180);} }
