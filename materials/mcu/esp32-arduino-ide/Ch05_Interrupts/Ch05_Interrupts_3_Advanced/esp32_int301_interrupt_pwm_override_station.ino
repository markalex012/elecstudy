const int buttonPin=13, ledPin=2; volatile bool overrideFlag=false; bool overrideOn=false; int duty=40;
void IRAM_ATTR onPress(){ overrideFlag=true; }
void setup(){ pinMode(buttonPin,INPUT_PULLUP); ledcSetup(0,5000,8); ledcAttachPin(ledPin,0); attachInterrupt(digitalPinToInterrupt(buttonPin), onPress, FALLING); }
void loop(){ if(overrideFlag){ overrideFlag=false; overrideOn=!overrideOn; delay(180);} if(overrideOn) ledcWrite(0,255); else { ledcWrite(0,duty); duty+=5; if(duty>180)duty=40; delay(60);} }
