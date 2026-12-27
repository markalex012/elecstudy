void setup(){}
void loop(){ for(int i=0;i<3;i++){ dacWrite(25,255); delay(100); dacWrite(25,0); delay(100); } delay(800); }
