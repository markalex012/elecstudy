const int p1=13, p2=14; volatile int winner=0; unsigned long startTime;
void IRAM_ATTR onP1(){ if(winner==0) winner=1; } void IRAM_ATTR onP2(){ if(winner==0) winner=2; }
void setup(){ Serial.begin(115200); pinMode(p1,INPUT_PULLUP); pinMode(p2,INPUT_PULLUP); attachInterrupt(digitalPinToInterrupt(p1), onP1, FALLING); attachInterrupt(digitalPinToInterrupt(p2), onP2, FALLING); startTime=millis(); }
void loop(){ if(winner!=0){ Serial.print("Winner "); Serial.print(winner); Serial.print(" time "); Serial.println(millis()-startTime); while(true){} } }
