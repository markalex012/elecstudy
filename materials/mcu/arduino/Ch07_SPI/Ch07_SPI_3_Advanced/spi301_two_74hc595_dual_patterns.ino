#include <SPI.h>

const int latchPin = 10;
byte leftPattern = 0b10101010;
byte rightPattern = 0b01010101;

void setup() {
  pinMode(latchPin, OUTPUT);
  SPI.begin();
  Serial.begin(9600);
  Serial.println("Two 74HC595 dual pattern demo");
}

void loop() {
  digitalWrite(latchPin, LOW);
  SPI.transfer(leftPattern);
  SPI.transfer(rightPattern);
  digitalWrite(latchPin, HIGH);
  Serial.println("Patterns sent to two chained registers");
  delay(800);

  leftPattern = ~leftPattern;
  rightPattern = ~rightPattern;
}
