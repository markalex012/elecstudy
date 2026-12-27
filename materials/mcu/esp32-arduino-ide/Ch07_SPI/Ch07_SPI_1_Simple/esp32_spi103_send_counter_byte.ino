#include <SPI.h>
const int csPin = 5;
byte counterValue = 0;

void setup() {
  pinMode(csPin, OUTPUT);
  digitalWrite(csPin, HIGH);
  SPI.begin(18, 19, 23, csPin);
}

void loop() {
  digitalWrite(csPin, LOW);
  SPI.transfer(counterValue++);
  digitalWrite(csPin, HIGH);
  delay(500);
}
