const int buttonPin = 13; volatile bool nextMode = false; int modeValue = 0;
void IRAM_ATTR onPress(){ nextMode = true; }
void setup(){ Serial.begin(115200); pinMode(buttonPin, INPUT_PULLUP); attachInterrupt(digitalPinToInterrupt(buttonPin), onPress, FALLING); }
void loop(){ if(nextMode){ nextMode = false; modeValue = (modeValue + 1) % 3; Serial.println(modeValue); delay(180);} }
