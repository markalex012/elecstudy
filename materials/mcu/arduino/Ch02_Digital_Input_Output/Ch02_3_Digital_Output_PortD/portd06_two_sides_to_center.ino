byte patterns[] = {
  0b10000001,
  0b01000010,
  0b00100100,
  0b00011000,
  0b00100100,
  0b01000010
};
int i = 0;

void setup() {
  DDRD = 0b11111111;
}

void loop() {
  PORTD = patterns[i];
  delay(200);

  i = i + 1;
  if (i > 5) {
    i = 0;
  }
}
