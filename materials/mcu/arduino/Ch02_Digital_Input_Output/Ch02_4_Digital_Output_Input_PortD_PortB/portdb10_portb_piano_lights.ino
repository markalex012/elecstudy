void setup() {
  DDRD = 0b11111111;
  DDRB = 0b00000000;
  PORTB = 0b11111111;
}

void loop() {
  PORTD = 0b00000000;

  if ((PINB & 0b00000001) == 0) {
    PORTD = 0b00000001;
  }

  if ((PINB & 0b00000010) == 0) {
    PORTD = 0b00000011;
  }

  if ((PINB & 0b00000100) == 0) {
    PORTD = 0b00000111;
  }

  if ((PINB & 0b00001000) == 0) {
    PORTD = 0b00001111;
  }

  if ((PINB & 0b00010000) == 0) {
    PORTD = 0b00011111;
  }

  if ((PINB & 0b00100000) == 0) {
    PORTD = 0b00111111;
  }
}
