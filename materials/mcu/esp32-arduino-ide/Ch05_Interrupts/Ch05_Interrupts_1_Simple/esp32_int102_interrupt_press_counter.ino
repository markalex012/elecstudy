const int buttonPin = 13; volatile int pressCount = 0;
void IRAM_ATTR onPress(){ pressCount++; }
void setup(){ Serial.begin(115200); pinMode(buttonPin, INPUT_PULLUP); attachInterrupt(digitalPinToInterrupt(buttonPin), onPress, FALLING); }
void loop(){ Serial.println(pressCount); delay(400); }
