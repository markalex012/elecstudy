const int p1=13, p2=14, led1=2, led2=4; volatile int winner=0;
void IRAM_ATTR onP1(){ if(winner==0) winner=1; } void IRAM_ATTR onP2(){ if(winner==0) winner=2; }
void setup(){ pinMode(p1,INPUT_PULLUP); pinMode(p2,INPUT_PULLUP); pinMode(led1,OUTPUT); pinMode(led2,OUTPUT); attachInterrupt(digitalPinToInterrupt(p1), onP1, FALLING); attachInterrupt(digitalPinToInterrupt(p2), onP2, FALLING); }
void loop(){ if(winner==1){ digitalWrite(led1,HIGH); digitalWrite(led2,LOW); } if(winner==2){ digitalWrite(led1,LOW); digitalWrite(led2,HIGH); } }
