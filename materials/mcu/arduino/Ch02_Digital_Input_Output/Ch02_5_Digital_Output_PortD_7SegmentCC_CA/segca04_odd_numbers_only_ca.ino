byte digitsCA[5] = {
  0b11111001,
  0b10110000,
  0b10010010,
  0b11111000,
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
  if (i > 4) {
    i = 0;
  }
}
