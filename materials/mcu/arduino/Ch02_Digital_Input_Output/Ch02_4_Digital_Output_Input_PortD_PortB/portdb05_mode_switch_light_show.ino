byte mode = 0;
byte lastB0 = 1;

void setup() {
  DDRD = 0b11111111;
  DDRB = 0b00000000;
  PORTB = 0b11111111;
}

void loop() {
  if ((PINB & 0b00000001) == 0 && lastB0 == 1) {
    mode = mode + 1;
    if (mode > 2) {
      mode = 0;
    }
    delay(200);
  }

  lastB0 = PINB & 0b00000001;

  if (mode == 0) {
    PORTD = 0b10101010;
    delay(200);
    PORTD = 0b01010101;
    delay(200);
  }

  if (mode == 1) {
    PORTD = 0b00001111;
    delay(200);
    PORTD = 0b11110000;
    delay(200);
  }

  if (mode == 2) {
    PORTD = 0b10000001;
    delay(200);
    PORTD = 0b01000010;
    delay(200);
    PORTD = 0b00100100;
    delay(200);
    PORTD = 0b00011000;
    delay(200);
  }
}
