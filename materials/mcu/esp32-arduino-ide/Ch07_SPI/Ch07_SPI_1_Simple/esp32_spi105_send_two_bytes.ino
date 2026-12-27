#include <SPI.h>
const int csPin = 5;

void setup() {
  pinMode(csPin, OUTPUT);
  digitalWrite(csPin, HIGH);
  SPI.begin(18, 19, 23, csPin);
}

void loop() {
  digitalWrite(csPin, LOW);
  SPI.transfer(0x12);
  SPI.transfer(0x34);
  digitalWrite(csPin, HIGH);
  delay(700);
}
