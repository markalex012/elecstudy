#include <SPI.h>
const int latchPin = 5;
void setup() { pinMode(latchPin, OUTPUT); SPI.begin(18, 19, 23, latchPin); }
void loop() {
  digitalWrite(latchPin, LOW);
  SPI.transfer(0x81);
  SPI.transfer(0x18);
  digitalWrite(latchPin, HIGH);
  delay(500);
  digitalWrite(latchPin, LOW);
  SPI.transfer(0x42);
  SPI.transfer(0x24);
  digitalWrite(latchPin, HIGH);
  delay(500);
}
