void setup() {
  DDRD = 0b11111111;
  DDRB = 0b00000000;
  PORTB = 0b11111111;
}

void loop() {
  if ((PINB & 0b00000001) == 0) {
    PORTD = 0b11111111;
  } else {
    PORTD = 0b00000000;
  }
}
