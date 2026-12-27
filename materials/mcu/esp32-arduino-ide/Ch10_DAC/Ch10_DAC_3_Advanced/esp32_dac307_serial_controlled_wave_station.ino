int modeValue=0;
void setup(){ Serial.begin(115200); }
void loop(){ if(Serial.available()) modeValue=Serial.parseInt(); if(modeValue==0) dacWrite(25,0); if(modeValue==1){ for(int i=0;i<256;i++){ dacWrite(25,i); delayMicroseconds(700);} } if(modeValue==2){ for(int i=255;i>=0;i--){ dacWrite(25,i); delayMicroseconds(700);} } if(modeValue==3){ dacWrite(25,255); delay(50); dacWrite(25,0); delay(50);} }
