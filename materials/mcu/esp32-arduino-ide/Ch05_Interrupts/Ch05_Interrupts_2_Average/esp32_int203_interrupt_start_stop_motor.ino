const int buttonPin=13, in1=18, in2=19, enA=23; volatile bool toggleRun=false; bool running=false;
void IRAM_ATTR onPress(){ toggleRun=true; }
void setup(){ pinMode(buttonPin,INPUT_PULLUP); pinMode(in1,OUTPUT); pinMode(in2,OUTPUT); digitalWrite(in1,HIGH); digitalWrite(in2,LOW); ledcSetup(0,1000,8); ledcAttachPin(enA,0); attachInterrupt(digitalPinToInterrupt(buttonPin), onPress, FALLING); }
void loop(){ if(toggleRun){ toggleRun=false; running=!running; ledcWrite(0, running ? 180 : 0); delay(180);} }
