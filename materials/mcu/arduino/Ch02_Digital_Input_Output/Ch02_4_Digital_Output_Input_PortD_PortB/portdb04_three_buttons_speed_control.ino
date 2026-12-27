byte pattern = 0b00000001;
int waitTime = 400;

void setup() {
  DDRD = 0b11111111;
  DDRB = 0b00000000;
  PORTB = 0b11111111;
}

void loop() {
  if ((PINB & 0b00000001) == 0) {
    waitTime = 700;
  }

  if ((PINB & 0b00000010) == 0) {
    waitTime = 300;
  }

  if ((PINB & 0b00000100) == 0) {
    waitTime = 100;
  }

  PORTD = pattern;
  delay(waitTime);

  pattern = pattern << 1;
  if (pattern == 0) {
    pattern = 0b00000001;
  }
}
