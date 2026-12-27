byte mapCC[] = {0x3F,0x06,0x5B,0x4F,0x66,0x6D,0x7D,0x07,0x7F,0x6F};
const int segPins[] = {2,4,5,18,19,21,22,23};
const int buttonPin = 13;
int digitValue = 0;
bool lastState = HIGH;
void setup(){ pinMode(buttonPin, INPUT_PULLUP); for(int i=0;i<8;i++) pinMode(segPins[i], OUTPUT); }
void show(byte value){ for(int i=0;i<8;i++) digitalWrite(segPins[i], (value >> i) & 1); }
void loop(){ bool s=digitalRead(buttonPin); if(lastState==HIGH&&s==LOW){ digitValue=(digitValue+1)%10; delay(200);} lastState=s; show(mapCC[digitValue]); }
