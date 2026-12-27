const int nextButton = 13;
const int guessButton = 14;
const int leds[] = {2, 4, 5, 18, 19, 21, 22, 23};
byte patterns[] = {0x3C, 0xC3};
int currentPattern = 0;
void setup() { pinMode(nextButton, INPUT_PULLUP); pinMode(guessButton, INPUT_PULLUP); for (int i = 0; i < 8; i++) pinMode(leds[i], OUTPUT); }
void writePattern(byte value) { for (int i = 0; i < 8; i++) digitalWrite(leds[i], (value >> i) & 1); }
void loop() {
  writePattern(patterns[currentPattern]);
  if (digitalRead(nextButton) == LOW) { currentPattern = 1 - currentPattern; delay(250); }
  if (digitalRead(guessButton) == LOW) { writePattern(currentPattern == 0 ? 0xFF : 0x00); delay(400); }
}
