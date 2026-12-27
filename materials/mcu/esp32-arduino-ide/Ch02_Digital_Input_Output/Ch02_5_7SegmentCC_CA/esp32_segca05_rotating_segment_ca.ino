const int segPins[] = {2,4,5,18,19,21,22,23};
void setup(){ for(int i=0;i<8;i++) pinMode(segPins[i], OUTPUT); }
void show(byte value){ for(int i=0;i<8;i++) digitalWrite(segPins[i], (value >> i) & 1); }
void loop(){ for(int i=0;i<8;i++){ show(~(1<<i)); delay(200); } }
