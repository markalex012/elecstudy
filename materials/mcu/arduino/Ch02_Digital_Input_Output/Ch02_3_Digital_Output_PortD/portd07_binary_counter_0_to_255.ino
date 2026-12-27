int number = 0;

void setup() {
  DDRD = 0b11111111;
}

void loop() {
  PORTD = number;
  delay(120);

  number = number + 1;
  if (number > 255) {
    number = 0;
  }
}
