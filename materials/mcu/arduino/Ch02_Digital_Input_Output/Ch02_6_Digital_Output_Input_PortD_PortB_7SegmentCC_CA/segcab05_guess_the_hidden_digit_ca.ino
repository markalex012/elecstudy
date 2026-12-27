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
int secret = 4;

void setup() {
  DDRD = 0b11111111;
  DDRB = 0b00000000;
  PORTB = 0b11111111;
  PORTD = 0b11111111;
}

void loop() {
  if ((PINB & 0b00000001) == 0) {
    if (secret == 4) {
      PORTD = digitsCA[4];
    } else {
      PORTD = digitsCA[0];
    }
    delay(1200);
    PORTD = 0b11111111;
    delay(300);
  }

  if ((PINB & 0b00000010) == 0) {
    if (secret == 7) {
      PORTD = digitsCA[7];
    } else {
      PORTD = digitsCA[0];
    }
    delay(1200);
    PORTD = 0b11111111;
    delay(300);
  }
}
