byte patterns[] = {
  0b00011000,
  0b00111100,
  0b01111110,
  0b11111111,
  0b01111110,
  0b00111100,
  0b00011000,
  0b00000000
};
int i = 0;

void setup() {
  DDRD = 0b11111111;
}

void loop() {
  PORTD = patterns[i];
  delay(180);

  i = i + 1;
  if (i > 7) {
    i = 0;
  }
}
