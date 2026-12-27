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
int smallNumbers[5] = {0, 1, 2, 3, 4};
int bigNumbers[5] = {5, 6, 7, 8, 9};
int index = 0;

void setup() {
  DDRD = 0b11111111;
  DDRB = 0b00000000;
  PORTB = 0b11111111;
}

void loop() {
  if ((PINB & 0b00000001) == 0) {
    PORTD = digitsCA[smallNumbers[index]];
    delay(500);
    index = index + 1;
    if (index > 4) {
      index = 0;
    }
  }

  if ((PINB & 0b00000010) == 0) {
    PORTD = digitsCA[bigNumbers[index]];
    delay(500);
    index = index + 1;
    if (index > 4) {
      index = 0;
    }
  }
}
