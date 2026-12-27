byte waveTable[] = {128,176,218,245,255,245,218,176,128,80,38,11,0,11,38,80};
void setup(){}
void loop(){ for(int i=0;i<16;i++){ dacWrite(25, waveTable[i]); delayMicroseconds(800); } }
