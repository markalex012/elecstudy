byte step = 0;

void setup() {
  DDRD = 0b11111111;
  DDRB = 0b00000000;
  PORTB = 0b11111111;
}

void loop() {
  PORTD = 0b00000000;

  if ((PINB & 0b00000001) == 0) {
    if (step == 0) {
      step = 1;
    } else {
      step = 0;
      PORTD = 0b11111111;
      delay(400);
      PORTD = 0b00000000;
      delay(400);
    }
    delay(250);
  }

  if ((PINB & 0b00000010) == 0) {
    if (step == 1) {
      PORTD = 0b00111100;
      delay(1200);
      step = 0;
    } else {
      step = 0;
      PORTD = 0b10000001;
      delay(400);
      PORTD = 0b00000000;
      delay(400);
    }
    delay(250);
  }
}
