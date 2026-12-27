byte patterns[] = {
  0b00000011,
  0b00000110,
  0b00001100,
  0b00011000,
  0b00110000,
  0b01100000,
  0b11000000,
  0b01100000,
  0b00110000,
  0b00011000,
  0b00001100,
  0b00000110
};
int i = 0;

void setup() {
  DDRD = 0b11111111;
}

void loop() {
  PORTD = patterns[i];
  delay(130);

  i = i + 1;
  if (i > 11) {
    i = 0;
  }
}
