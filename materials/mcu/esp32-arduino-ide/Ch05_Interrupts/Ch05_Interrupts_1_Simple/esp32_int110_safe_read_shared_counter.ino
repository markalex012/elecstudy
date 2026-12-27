const int buttonPin = 13; volatile long counterValue = 0;
void IRAM_ATTR onPress(){ counterValue++; }
void setup(){ Serial.begin(115200); pinMode(buttonPin, INPUT_PULLUP); attachInterrupt(digitalPinToInterrupt(buttonPin), onPress, FALLING); }
void loop(){ noInterrupts(); long copyValue = counterValue; interrupts(); Serial.println(copyValue); delay(300); }
