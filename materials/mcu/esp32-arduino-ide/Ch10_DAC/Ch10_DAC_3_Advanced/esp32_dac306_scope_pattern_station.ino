byte pattern[] = {0,50,100,150,200,255,200,150,100,50};
void setup(){}
void loop(){ for(int i=0;i<10;i++){ dacWrite(25,pattern[i]); delayMicroseconds(900); } }
