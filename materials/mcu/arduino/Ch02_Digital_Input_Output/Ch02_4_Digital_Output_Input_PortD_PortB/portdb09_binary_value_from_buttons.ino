byte value;

void setup() {
  DDRD = 0b11111111;
  DDRB = 0b00000000;
  PORTB = 0b11111111;
}

void loop() {
  value = (~PINB) & 0b00001111;
  PORTD = value;
  delay(50);
}
