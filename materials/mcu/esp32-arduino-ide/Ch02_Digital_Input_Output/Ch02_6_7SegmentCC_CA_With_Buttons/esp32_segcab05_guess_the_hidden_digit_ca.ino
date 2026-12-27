byte mapCA[] = {0xC0,0xF9,0xA4,0xB0,0x99,0x92,0x82,0xF8,0x80,0x90};
const int segPins[] = {2,4,5,18,19,21,22,23};
const int changeButton = 13, checkButton = 14;
int guessValue = 0;
const int secretValue = 7;
void setup(){ Serial.begin(115200); pinMode(changeButton, INPUT_PULLUP); pinMode(checkButton, INPUT_PULLUP); for(int i=0;i<8;i++) pinMode(segPins[i], OUTPUT); }
void show(byte value){ for(int i=0;i<8;i++) digitalWrite(segPins[i], (value >> i) & 1); }
void loop(){ if(digitalRead(changeButton)==LOW){ guessValue=(guessValue+1)%10; delay(200);} if(digitalRead(checkButton)==LOW){ Serial.println(guessValue==secretValue ? "Correct" : "Wrong"); delay(300);} show(mapCA[guessValue]); }
