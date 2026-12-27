const int buttonPin=13, redPin=2, greenPin=4, bluePin=5; volatile bool nextMode=false; int modeValue=0;
void IRAM_ATTR onPress(){ nextMode=true; }
void setup(){ pinMode(buttonPin,INPUT_PULLUP); ledcSetup(0,5000,8); ledcSetup(1,5000,8); ledcSetup(2,5000,8); ledcAttachPin(redPin,0); ledcAttachPin(greenPin,1); ledcAttachPin(bluePin,2); attachInterrupt(digitalPinToInterrupt(buttonPin), onPress, FALLING); }
void loop(){ if(nextMode){ nextMode=false; modeValue=(modeValue+1)%4; delay(180);} if(modeValue==0){ ledcWrite(0,255); ledcWrite(1,0); ledcWrite(2,0);} if(modeValue==1){ ledcWrite(0,0); ledcWrite(1,255); ledcWrite(2,0);} if(modeValue==2){ ledcWrite(0,0); ledcWrite(1,0); ledcWrite(2,255);} if(modeValue==3){ ledcWrite(0,255); ledcWrite(1,255); ledcWrite(2,255);} }
