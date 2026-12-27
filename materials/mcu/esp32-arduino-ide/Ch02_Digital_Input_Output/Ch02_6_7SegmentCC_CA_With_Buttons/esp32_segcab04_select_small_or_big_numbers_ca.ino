byte mapCA[] = {0xC0,0xF9,0xA4,0xB0,0x99,0x92,0x82,0xF8,0x80,0x90};
const int segPins[] = {2,4,5,18,19,21,22,23};
const int modeButton = 13, nextButton = 14;
int digitValue = 0;
bool bigSet = false;
void setup(){ pinMode(modeButton, INPUT_PULLUP); pinMode(nextButton, INPUT_PULLUP); for(int i=0;i<8;i++) pinMode(segPins[i], OUTPUT); }
void show(byte value){ for(int i=0;i<8;i++) digitalWrite(segPins[i], (value >> i) & 1); }
void loop(){ if(digitalRead(modeButton)==LOW){ bigSet=!bigSet; delay(200);} if(digitalRead(nextButton)==LOW){ digitValue++; delay(200);} int number = bigSet ? (5 + digitValue % 5) : (digitValue % 5); show(mapCA[number]); }
