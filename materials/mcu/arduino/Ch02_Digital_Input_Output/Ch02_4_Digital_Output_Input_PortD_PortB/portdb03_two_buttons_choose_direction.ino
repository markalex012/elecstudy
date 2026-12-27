byte pattern = 0b00000001;

void setup() {
  DDRD = 0b11111111;
  DDRB = 0b00000000;
  PORTB = 0b11111111;
}

void loop() {
  PORTD = pattern;
  delay(150);

  if ((PINB & 0b00000001) == 0) {
    pattern = pattern << 1;
    if (pattern == 0) {
      pattern = 0b00000001;
    }
  }

  if ((PINB & 0b00000010) == 0) {
    pattern = pattern >> 1;
    if (pattern == 0) {
      pattern = 0b10000000;
    }
  }
}
