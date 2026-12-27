const int buttons[] = {13, 14, 25};
const int leds[] = {2, 4, 5, 18, 19, 21, 22, 23};
int speedValue = 150;
int indexValue = 0;
void setup() { for (int i = 0; i < 3; i++) pinMode(buttons[i], INPUT_PULLUP); for (int i = 0; i < 8; i++) pinMode(leds[i], OUTPUT); }
void loop() {
  if (digitalRead(buttons[0]) == LOW) { speedValue = 300; delay(180); }
  if (digitalRead(buttons[1]) == LOW) { speedValue = 150; delay(180); }
  if (digitalRead(buttons[2]) == LOW) { speedValue = 60; delay(180); }
  for (int i = 0; i < 8; i++) digitalWrite(leds[i], i == indexValue ? HIGH : LOW);
  delay(speedValue);
  indexValue = (indexValue + 1) % 8;
}
