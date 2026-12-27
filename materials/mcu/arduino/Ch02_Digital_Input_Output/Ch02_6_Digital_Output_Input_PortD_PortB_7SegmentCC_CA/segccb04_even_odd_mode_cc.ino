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
int evenNumbers[5] = {0, 2, 4, 6, 8};
int oddNumbers[5] = {1, 3, 5, 7, 9};
int index = 0;

void setup() {
  DDRD = 0b11111111;
  DDRB = 0b00000000;
  PORTB = 0b11111111;
}

void loop() {
  if ((PINB & 0b00000001) == 0) {
    PORTD = digitsCC[evenNumbers[index]];
    delay(500);
    index = index + 1;
    if (index > 4) {
      index = 0;
    }
  }

  if ((PINB & 0b00000010) == 0) {
    PORTD = digitsCC[oddNumbers[index]];
    delay(500);
    index = index + 1;
    if (index > 4) {
      index = 0;
    }
  }
}
