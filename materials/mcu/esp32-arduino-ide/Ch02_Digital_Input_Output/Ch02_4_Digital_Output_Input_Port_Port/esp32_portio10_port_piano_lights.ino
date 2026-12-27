const int buttons[] = {13, 14, 25, 26, 27};
const int leds[] = {2, 4, 5, 18, 19, 21, 22, 23};
void setup() { for (int i = 0; i < 5; i++) pinMode(buttons[i], INPUT_PULLUP); for (int i = 0; i < 8; i++) pinMode(leds[i], OUTPUT); }
void loop() {
  for (int i = 0; i < 8; i++) digitalWrite(leds[i], LOW);
  for (int i = 0; i < 5; i++) if (digitalRead(buttons[i]) == LOW) digitalWrite(leds[i], HIGH);
  for (int i = 0; i < 5; i++) if (digitalRead(buttons[i]) == LOW) digitalWrite(7 - i, HIGH);
}
