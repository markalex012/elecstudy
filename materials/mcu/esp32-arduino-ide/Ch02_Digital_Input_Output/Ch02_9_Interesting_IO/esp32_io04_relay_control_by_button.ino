const int relayPin=26, buttonPin=13;
bool stateValue=false, lastState=HIGH;
void setup(){ pinMode(relayPin, OUTPUT); pinMode(buttonPin, INPUT_PULLUP); }
void loop(){ bool s=digitalRead(buttonPin); if(lastState==HIGH && s==LOW){ stateValue=!stateValue; digitalWrite(relayPin,stateValue); delay(200);} lastState=s; }
