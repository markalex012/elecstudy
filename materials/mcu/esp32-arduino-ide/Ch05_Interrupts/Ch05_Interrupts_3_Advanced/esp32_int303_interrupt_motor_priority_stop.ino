const int stopPin=13, in1=18, in2=19, enA=23; volatile bool stopNow=false;
void IRAM_ATTR onStop(){ stopNow=true; }
void setup(){ pinMode(stopPin,INPUT_PULLUP); pinMode(in1,OUTPUT); pinMode(in2,OUTPUT); digitalWrite(in1,HIGH); digitalWrite(in2,LOW); ledcSetup(0,1000,8); ledcAttachPin(enA,0); attachInterrupt(digitalPinToInterrupt(stopPin), onStop, FALLING); }
void loop(){ if(stopNow){ ledcWrite(0,0); } else { ledcWrite(0,180); } }
