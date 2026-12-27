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
byte lastUp = 1;
byte lastDown = 1;

void setup() {
  DDRD = 0b11111111;
  DDRB = 0b00000000;
  PORTB = 0b11111111;
}

void loop() {
  PORTD = digitsCC[number];

  if ((PINB & 0b00000001) == 0 && lastUp == 1) {
    number = number + 1;
    if (number > 9) {
      number = 0;
    }
    delay(200);
  }

  if ((PINB & 0b00000010) == 0 && lastDown == 1) {
    number = number - 1;
    if (number < 0) {
      number = 9;
    }
    delay(200);
  }

  lastUp = PINB & 0b00000001;
  lastDown = PINB & 0b00000010;
}
