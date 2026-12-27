byte pattern = 0b00000001;
int direction = 1;

void setup() {
  DDRD = 0b11111111;
}

void loop() {
  PORTD = pattern;
  delay(140);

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
