byte mapCA[] = {0xC0,0xF9,0xA4,0xB0,0x99,0x92,0x82,0xF8,0x80,0x90};
const int segPins[] = {2,4,5,18,19,21,22,23};
const int buttonPin = 13;
int digitValue = 0;
void setup(){ pinMode(buttonPin, INPUT_PULLUP); for(int i=0;i<8;i++) pinMode(segPins[i], OUTPUT); }
void show(byte value){ for(int i=0;i<8;i++) digitalWrite(segPins[i], (value >> i) & 1); }
void loop(){ if(digitalRead(buttonPin)==LOW){ digitValue=(digitValue+1)%10; delay(200);} show(mapCA[digitValue]); }
