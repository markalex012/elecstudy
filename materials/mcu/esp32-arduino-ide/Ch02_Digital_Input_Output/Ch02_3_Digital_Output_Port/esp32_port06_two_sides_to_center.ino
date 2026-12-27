const int leds[] = {2, 4, 5, 18, 19, 21, 22, 23};
void setup() { for (int i = 0; i < 8; i++) pinMode(leds[i], OUTPUT); }
void writePattern(byte value) { for (int i = 0; i < 8; i++) digitalWrite(leds[i], (value >> i) & 1); }
void loop() {
  byte patterns[] = {0x81, 0x42, 0x24, 0x18, 0x24, 0x42};
  for (int i = 0; i < 6; i++) { writePattern(patterns[i]); delay(180); }
}
