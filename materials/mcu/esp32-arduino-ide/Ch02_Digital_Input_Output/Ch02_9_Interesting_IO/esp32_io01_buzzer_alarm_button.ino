const int buttonPin=13, buzzerPin=27;
void setup(){ pinMode(buttonPin, INPUT_PULLUP); pinMode(buzzerPin, OUTPUT); }
void loop(){ digitalWrite(buzzerPin, digitalRead(buttonPin)==LOW ? HIGH : LOW); }
