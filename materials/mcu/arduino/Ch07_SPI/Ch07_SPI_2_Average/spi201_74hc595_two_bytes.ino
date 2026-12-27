#include <SPI.h>

const int latchPin = 10;

void setup() {
  pinMode(latchPin, OUTPUT);
  SPI.begin();
  Serial.begin(9600);
  Serial.println("74HC595 two-byte transfer");
}

void loop() {
  digitalWrite(latchPin, LOW);
  SPI.transfer(0b10101010);
  SPI.transfer(0b01010101);
  digitalWrite(latchPin, HIGH);
  Serial.println("Sent two patterns");
  delay(1000);
}
