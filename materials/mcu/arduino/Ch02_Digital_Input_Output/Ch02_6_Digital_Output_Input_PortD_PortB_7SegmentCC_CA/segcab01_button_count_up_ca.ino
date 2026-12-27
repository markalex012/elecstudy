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
int number = 0;
byte lastButton = 1;

void setup() {
  DDRD = 0b11111111;
  DDRB = 0b00000000;
  PORTB = 0b11111111;
}

void loop() {
  PORTD = digitsCA[number];

  if ((PINB & 0b00000001) == 0 && lastButton == 1) {
    number = number + 1;
    if (number > 9) {
      number = 0;
    }
    delay(200);
  }

  lastButton = PINB & 0b00000001;
}
