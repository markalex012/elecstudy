#include <SPI.h>

const int csPin = 10;

void sendMax(byte reg, byte data) {
  digitalWrite(csPin, LOW);
  SPI.transfer(reg);
  SPI.transfer(data);
  digitalWrite(csPin, HIGH);
}

void setup() {
  pinMode(csPin, OUTPUT);
  SPI.begin();
  Serial.begin(9600);

  sendMax(0x0C, 0x01);
  sendMax(0x09, 0x00);
  sendMax(0x0A, 0x08);
  sendMax(0x0B, 0x07);
  sendMax(0x01, 0xFF);

  Serial.println("MAX7219 initialized");
}

void loop() {
}
