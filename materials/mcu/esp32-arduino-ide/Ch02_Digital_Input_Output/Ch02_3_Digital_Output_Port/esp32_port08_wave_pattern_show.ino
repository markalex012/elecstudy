const int leds[] = {2, 4, 5, 18, 19, 21, 22, 23};
byte patterns[] = {0x11, 0x22, 0x44, 0x88, 0x44, 0x22};
void setup() { for (int i = 0; i < 8; i++) pinMode(leds[i], OUTPUT); }
void writePattern(byte value) { for (int i = 0; i < 8; i++) digitalWrite(leds[i], (value >> i) & 1); }
void loop() { for (int i = 0; i < 6; i++) { writePattern(patterns[i]); delay(160); } }
