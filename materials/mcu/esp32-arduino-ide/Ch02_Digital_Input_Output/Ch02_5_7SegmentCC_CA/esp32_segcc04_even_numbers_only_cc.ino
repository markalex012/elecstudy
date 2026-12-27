byte digitMapCC[] = {0x3F,0x06,0x5B,0x4F,0x66,0x6D,0x7D,0x07,0x7F,0x6F};
const int segPins[] = {2,4,5,18,19,21,22,23};
void setup(){ for(int i=0;i<8;i++) pinMode(segPins[i], OUTPUT); }
void show(byte value){ for(int i=0;i<8;i++) digitalWrite(segPins[i], (value >> i) & 1); }
void loop(){ for(int i=0;i<10;i+=2){ show(digitMapCC[i]); delay(500); } }
