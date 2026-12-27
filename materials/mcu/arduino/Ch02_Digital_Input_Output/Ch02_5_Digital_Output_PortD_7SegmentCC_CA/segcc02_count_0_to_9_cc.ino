byte digitsCC[10] = {
  0b00111111,
  0b00000110,
  0b01011011,
  0b01001111,
  0b01100110,
  0b01101101,
  0b01111101,
  0b00000111,
  0b01111111,
  0b01101111
};
int i = 0;

void setup() {
  DDRD = 0b11111111;
}

void loop() {
  PORTD = digitsCC[i];
  delay(700);

  i = i + 1;
  if (i > 9) {
    i = 0;
  }
}
