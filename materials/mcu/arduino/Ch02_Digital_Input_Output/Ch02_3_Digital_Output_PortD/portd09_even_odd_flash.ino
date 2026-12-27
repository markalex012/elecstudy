void setup() {
  DDRD = 0b11111111;
}

void loop() {
  PORTD = 0b01010101;
  delay(250);
  PORTD = 0b10101010;
  delay(250);
}
