byte pattern = 0b00000001;
int direction = 1;

void setup() {
  DDRD = 0b11111111;
  DDRB = 0b00000000;
  PORTB = 0b11111111;
}

void loop() {
  PORTD = pattern;
  delay(100);

  if ((PINB & 0b00000001) == 0) {
    if (pattern == 0b00011000) {
      PORTD = 0b11111111;
      delay(800);
    } else {
      PORTD = 0b10000001;
      delay(800);
    }
  }

  if (direction == 1) {
    pattern = pattern << 1;
    if (pattern == 0b10000000) {
      direction = -1;
    }
  } else {
    pattern = pattern >> 1;
    if (pattern == 0b00000001) {
      direction = 1;
    }
  }
}
