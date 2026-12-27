const int leds[] = {2, 4, 5, 18, 19, 21, 22, 23};
void setup() { for (int i = 0; i < 8; i++) pinMode(leds[i], OUTPUT); }
void writePattern(byte value) { for (int i = 0; i < 8; i++) digitalWrite(leds[i], (value >> i) & 1); }
void loop() {
  for (int i = 0; i < 8; i++) { writePattern((1 << (i + 1)) - 1); delay(150); }
  for (int i = 7; i >= 0; i--) { writePattern(i == 0 ? 0 : ((1 << i) - 1)); delay(150); }
}
