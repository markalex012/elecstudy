const int buttonPin = 13;
const int leds[] = {2, 4, 5, 18, 19, 21, 22, 23};
void setup() { pinMode(buttonPin, INPUT_PULLUP); for (int i = 0; i < 8; i++) pinMode(leds[i], OUTPUT); }
void loop() { for (int i = 0; i < 8; i++) digitalWrite(leds[i], digitalRead(buttonPin) == LOW ? HIGH : LOW); }
