const int leftButton = 13;
const int rightButton = 14;
const int leds[] = {2, 4, 5, 18, 19, 21, 22, 23};
int indexValue = 0;
void setup() { pinMode(leftButton, INPUT_PULLUP); pinMode(rightButton, INPUT_PULLUP); for (int i = 0; i < 8; i++) pinMode(leds[i], OUTPUT); }
void showIndex() { for (int i = 0; i < 8; i++) digitalWrite(leds[i], i == indexValue ? HIGH : LOW); }
void loop() {
  showIndex();
  if (digitalRead(leftButton) == LOW) { indexValue--; if (indexValue < 0) indexValue = 7; delay(180); }
  if (digitalRead(rightButton) == LOW) { indexValue++; if (indexValue > 7) indexValue = 0; delay(180); }
}
