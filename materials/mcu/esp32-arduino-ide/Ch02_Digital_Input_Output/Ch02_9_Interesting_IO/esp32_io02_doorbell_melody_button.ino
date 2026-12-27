const int buttonPin=13, buzzerPin=27;
void setup(){ pinMode(buttonPin, INPUT_PULLUP); }
void loop(){ if(digitalRead(buttonPin)==LOW){ tone(buzzerPin,523,200); delay(250); tone(buzzerPin,659,200); delay(400);} }
