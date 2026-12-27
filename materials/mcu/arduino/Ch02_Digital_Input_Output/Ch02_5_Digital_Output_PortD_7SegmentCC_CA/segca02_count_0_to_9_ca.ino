byte digitsCA[10] = {
  0b11000000,
  0b11111001,
  0b10100100,
  0b10110000,
  0b10011001,
  0b10010010,
  0b10000010,
  0b11111000,
  0b10000000,
  0b10010000
};
int i = 0;

void setup() {
  DDRD = 0b11111111;
}

void loop() {
  PORTD = digitsCA[i];
  delay(700);

  i = i + 1;
  if (i > 9) {
    i = 0;
  }
}
