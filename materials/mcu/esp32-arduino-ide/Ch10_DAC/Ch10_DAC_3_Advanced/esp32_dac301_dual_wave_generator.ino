void setup(){}
void loop(){ for(int i=0;i<256;i++){ dacWrite(25,i); dacWrite(26,255-i); delayMicroseconds(500); } }
