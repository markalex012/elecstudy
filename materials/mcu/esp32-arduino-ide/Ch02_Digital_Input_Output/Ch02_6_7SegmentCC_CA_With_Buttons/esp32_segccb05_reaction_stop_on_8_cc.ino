byte mapCC[] = {0x3F,0x06,0x5B,0x4F,0x66,0x6D,0x7D,0x07,0x7F,0x6F};
const int segPins[] = {2,4,5,18,19,21,22,23};
const int stopButton = 13;
int digitValue = 0;
void setup(){ Serial.begin(115200); pinMode(stopButton, INPUT_PULLUP); for(int i=0;i<8;i++) pinMode(segPins[i], OUTPUT); }
void show(byte value){ for(int i=0;i<8;i++) digitalWrite(segPins[i], (value >> i) & 1); }
void loop(){ show(mapCC[digitValue]); delay(180); if(digitalRead(stopButton)==LOW){ Serial.println(digitValue==8 ? "Win" : "Miss"); delay(500);} digitValue=(digitValue+1)%10; }
