#include <SPI.h>
const int latchPin = 5;

void setup() {
  pinMode(latchPin, OUTPUT);
  SPI.begin(18, 19, 23, latchPin);
}

void loop() {
  for (int value = 0; value < 256; value++) {
    digitalWrite(latchPin, LOW);
    SPI.transfer(value);
    digitalWrite(latchPin, HIGH);
    delay(80);
  }
}
