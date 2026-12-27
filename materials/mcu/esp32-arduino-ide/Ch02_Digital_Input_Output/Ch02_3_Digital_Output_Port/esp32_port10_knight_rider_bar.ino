const int leds[] = {2, 4, 5, 18, 19, 21, 22, 23};
byte patterns[] = {0x03, 0x06, 0x0C, 0x18, 0x30, 0x60, 0xC0, 0x60, 0x30, 0x18, 0x0C, 0x06};
void setup() { for (int i = 0; i < 8; i++) pinMode(leds[i], OUTPUT); }
void writePattern(byte value) { for (int i = 0; i < 8; i++) digitalWrite(leds[i], (value >> i) & 1); }
void loop() { for (int i = 0; i < 12; i++) { writePattern(patterns[i]); delay(120); } }
