void setup() {
  DDRD = 0b11111111;
}

void loop() {
  PORTD = 0b11111111;
  delay(500);
  PORTD = 0b00000000;
  delay(500);
}
