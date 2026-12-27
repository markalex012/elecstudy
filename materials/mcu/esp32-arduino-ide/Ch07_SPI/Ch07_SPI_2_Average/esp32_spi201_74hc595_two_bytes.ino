#include <SPI.h>
const int latchPin = 5;

void setup() {
  pinMode(latchPin, OUTPUT);
  SPI.begin(18, 19, 23, latchPin);
}

void loop() {
  digitalWrite(latchPin, LOW);
  SPI.transfer(0xAA);
  SPI.transfer(0x55);
  digitalWrite(latchPin, HIGH);
  delay(700);
}
