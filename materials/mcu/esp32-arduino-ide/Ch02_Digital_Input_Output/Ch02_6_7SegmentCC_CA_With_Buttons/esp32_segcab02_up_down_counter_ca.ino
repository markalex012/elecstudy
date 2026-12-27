byte mapCA[] = {0xC0,0xF9,0xA4,0xB0,0x99,0x92,0x82,0xF8,0x80,0x90};
const int segPins[] = {2,4,5,18,19,21,22,23};
const int upButton = 13, downButton = 14;
int digitValue = 0;
void setup(){ pinMode(upButton, INPUT_PULLUP); pinMode(downButton, INPUT_PULLUP); for(int i=0;i<8;i++) pinMode(segPins[i], OUTPUT); }
void show(byte value){ for(int i=0;i<8;i++) digitalWrite(segPins[i], (value >> i) & 1); }
void loop(){ if(digitalRead(upButton)==LOW){ digitValue=(digitValue+1)%10; delay(200);} if(digitalRead(downButton)==LOW){ digitValue=(digitValue+9)%10; delay(200);} show(mapCA[digitValue]); }
