#include <SPI.h>
const int latchPin = 5;

void setup() {
  pinMode(latchPin, OUTPUT);
  SPI.begin(18, 19, 23, latchPin);
}

void loop() {
  for (int i = 0; i < 8; i++) {
    digitalWrite(latchPin, LOW);
    SPI.transfer(1 << i);
    digitalWrite(latchPin, HIGH);
    delay(150);
  }
}
