void setup() {
  DDRD = 0b11111111;
  DDRB = 0b00000000;
  PORTB = 0b11111111;
}

void loop() {
  PORTD = 0b00000000;

  while ((PINB & 0b00000011) == 0b00000011) {
  }

  if ((PINB & 0b00000001) == 0) {
    PORTD = 0b00001111;
    delay(1500);
  }

  if ((PINB & 0b00000010) == 0) {
    PORTD = 0b11110000;
    delay(1500);
  }
}
