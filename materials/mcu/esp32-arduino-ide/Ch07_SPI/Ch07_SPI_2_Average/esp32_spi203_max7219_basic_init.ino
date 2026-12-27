#include <SPI.h>
const int csPin = 5;
void sendCmd(byte reg, byte data) {
  digitalWrite(csPin, LOW);
  SPI.transfer(reg);
  SPI.transfer(data);
  digitalWrite(csPin, HIGH);
}
void setup() {
  pinMode(csPin, OUTPUT);
  SPI.begin(18, 19, 23, csPin);
  sendCmd(0x0C, 0x01);
  sendCmd(0x09, 0xFF);
  sendCmd(0x0B, 0x07);
  sendCmd(0x0A, 0x08);
}
void loop() {}
