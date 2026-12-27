const int buttonPin = 13, ledPin = 2; volatile bool toggleRequest = false; bool ledState = false;
void IRAM_ATTR onPress(){ toggleRequest = true; }
void setup(){ pinMode(buttonPin, INPUT_PULLUP); pinMode(ledPin, OUTPUT); attachInterrupt(digitalPinToInterrupt(buttonPin), onPress, FALLING); }
void loop(){ if(toggleRequest){ toggleRequest = false; ledState = !ledState; digitalWrite(ledPin, ledState); delay(180); } }
