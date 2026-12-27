#include <SPI.h>

const int latchPin = 10;
byte pattern = 0b00000001;

void setup() {
  Serial.begin(9600);
  pinMode(latchPin, OUTPUT);
  SPI.begin();
  Serial.println("74HC595 running light using SPI");
}

void loop() {
  digitalWrite(latchPin, LOW);
  SPI.transfer(pattern);
  digitalWrite(latchPin, HIGH);
  delay(200);

  pattern = pattern << 1;
  if (pattern == 0) {
    pattern = 0b00000001;
  }
}
