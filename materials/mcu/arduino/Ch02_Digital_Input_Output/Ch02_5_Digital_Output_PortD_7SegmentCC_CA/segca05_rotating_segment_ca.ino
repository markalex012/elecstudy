byte patterns[] = {
  0b11111110,
  0b11111101,
  0b11111011,
  0b11110111,
  0b11101111,
  0b11011111,
  0b10111111,
  0b11011111,
  0b11101111,
  0b11110111,
  0b11111011,
  0b11111101
};
int i = 0;

void setup() {
  DDRD = 0b11111111;
}

void loop() {
  PORTD = patterns[i];
  delay(180);

  i = i + 1;
  if (i > 11) {
    i = 0;
  }
}
