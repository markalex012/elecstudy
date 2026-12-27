const int buttonPin=13; volatile unsigned long lastPressTime=0;
void IRAM_ATTR onPress(){ lastPressTime=millis(); }
void setup(){ Serial.begin(115200); pinMode(buttonPin,INPUT_PULLUP); attachInterrupt(digitalPinToInterrupt(buttonPin), onPress, FALLING); }
void loop(){ noInterrupts(); unsigned long copyTime=lastPressTime; interrupts(); Serial.println(copyTime); delay(300); }
