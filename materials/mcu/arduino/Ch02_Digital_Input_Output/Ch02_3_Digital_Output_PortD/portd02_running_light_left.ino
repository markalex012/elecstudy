byte pattern = 0b00000001;

void setup() {
  DDRD = 0b11111111;
}

void loop() {
  PORTD = pattern;
  delay(180);

  pattern = pattern << 1;

  if (pattern == 0) {
    pattern = 0b00000001;
  }
}
