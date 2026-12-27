void setup(){}
void pulseTone(int gap){ for(int i=0;i<80;i++){ dacWrite(25,255); delayMicroseconds(gap); dacWrite(25,0); delayMicroseconds(gap); } }
void loop(){ pulseTone(150); delay(200); pulseTone(90); delay(600); }
