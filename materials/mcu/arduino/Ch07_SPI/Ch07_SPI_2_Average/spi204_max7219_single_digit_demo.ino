#include <SPI.h>

const int csPin = 10;
byte digits[10] = {0x7E, 0x30, 0x6D, 0x79, 0x33, 0x5B, 0x5F, 0x70, 0x7F, 0x7B};
int number = 0;

void sendMax(byte reg, byte data) {
  digitalWrite(csPin, LOW);
  SPI.transfer(reg);
  SPI.transfer(data);
  digitalWrite(csPin, HIGH);
}

void setup() {
  pinMode(csPin, OUTPUT);
  SPI.begin();
  sendMax(0x0C, 0x01);
  sendMax(0x09, 0x00);
  sendMax(0x0A, 0x08);
  sendMax(0x0B, 0x00);
}

void loop() {
  sendMax(0x01, digits[number]);
  delay(700);
  number++;
  if (number > 9) {
    number = 0;
  }
}
