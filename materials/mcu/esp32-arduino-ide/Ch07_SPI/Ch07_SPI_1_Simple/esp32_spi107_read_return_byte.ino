#include <SPI.h>
const int csPin = 5;

void setup() {
  Serial.begin(115200);
  pinMode(csPin, OUTPUT);
  digitalWrite(csPin, HIGH);
  SPI.begin(18, 19, 23, csPin);
}

void loop() {
  digitalWrite(csPin, LOW);
  byte value = SPI.transfer(0x00);
  digitalWrite(csPin, HIGH);
  Serial.println(value, HEX);
  delay(600);
}
