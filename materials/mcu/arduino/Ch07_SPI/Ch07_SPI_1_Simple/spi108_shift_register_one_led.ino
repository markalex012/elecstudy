#include <SPI.h>

const int latchPin = 10;

void setup() {
  Serial.begin(9600);
  pinMode(latchPin, OUTPUT);
  SPI.begin();
  Serial.println("74HC595 one LED using SPI");
}

void loop() {
  digitalWrite(latchPin, LOW);
  SPI.transfer(0b00000001);
  digitalWrite(latchPin, HIGH);
  delay(500);

  digitalWrite(latchPin, LOW);
  SPI.transfer(0b00000000);
  digitalWrite(latchPin, HIGH);
  delay(500);
}
