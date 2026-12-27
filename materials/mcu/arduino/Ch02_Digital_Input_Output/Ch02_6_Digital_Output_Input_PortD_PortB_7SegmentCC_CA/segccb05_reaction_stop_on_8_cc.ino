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
int number = 0;

void setup() {
  DDRD = 0b11111111;
  DDRB = 0b00000000;
  PORTB = 0b11111111;
}

void loop() {
  PORTD = digitsCC[number];
  delay(150);

  if ((PINB & 0b00000001) == 0) {
    if (number == 8) {
      PORTD = digitsCC[8];
      delay(1500);
    } else {
      PORTD = digitsCC[0];
      delay(1500);
    }
  }

  number = number + 1;
  if (number > 9) {
    number = 0;
  }
}
