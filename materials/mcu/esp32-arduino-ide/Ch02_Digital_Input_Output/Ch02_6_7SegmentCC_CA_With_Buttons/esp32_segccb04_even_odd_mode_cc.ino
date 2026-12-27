byte mapCC[] = {0x3F,0x06,0x5B,0x4F,0x66,0x6D,0x7D,0x07,0x7F,0x6F};
const int segPins[] = {2,4,5,18,19,21,22,23};
const int modeButton = 13, nextButton = 14;
int indexValue = 0; int modeValue = 0;
void setup(){ pinMode(modeButton, INPUT_PULLUP); pinMode(nextButton, INPUT_PULLUP); for(int i=0;i<8;i++) pinMode(segPins[i], OUTPUT); }
void show(byte value){ for(int i=0;i<8;i++) digitalWrite(segPins[i], (value >> i) & 1); }
void loop(){ if(digitalRead(modeButton)==LOW){ modeValue=1-modeValue; delay(200);} if(digitalRead(nextButton)==LOW){ indexValue++; delay(200);} int digitValue = modeValue==0 ? (indexValue*2)%10 : ((indexValue*2)+1)%10; show(mapCC[digitValue]); }
