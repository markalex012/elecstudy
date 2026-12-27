const int leds[] = {2, 4, 5, 18, 19, 21, 22, 23};

void setup() {
  for (int i = 0; i < 8; i++) {
    pinMode(leds[i], OUTPUT);
  }
}

void writePattern(byte value) {
  for (int i = 0; i < 8; i++) {
    digitalWrite(leds[i], (value >> i) & 1);
  }
}

void loop() {
  writePattern(0xFF);
  delay(400);
  writePattern(0x00);
  delay(400);
}
