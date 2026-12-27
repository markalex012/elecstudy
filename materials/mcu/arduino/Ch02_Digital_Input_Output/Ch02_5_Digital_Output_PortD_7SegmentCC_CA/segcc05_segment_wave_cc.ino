byte patterns[] = {
  0b00000001,
  0b00000010,
  0b00000100,
  0b00001000,
  0b00010000,
  0b00100000,
  0b01000000,
  0b00100000,
  0b00010000,
  0b00001000,
  0b00000100,
  0b00000010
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
