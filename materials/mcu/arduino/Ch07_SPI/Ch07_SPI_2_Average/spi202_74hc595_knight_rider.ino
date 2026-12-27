#include <SPI.h>

const int latchPin = 10;
byte patterns[] = {
  0b00000001,
  0b00000010,
  0b00000100,
  0b00001000,
  0b00010000,
  0b00100000,
  0b01000000,
  0b10000000,
  0b01000000,
  0b00100000,
  0b00010000,
  0b00001000,
  0b00000100,
  0b00000010
};
int i = 0;

void setup() {
  pinMode(latchPin, OUTPUT);
  SPI.begin();
  Serial.begin(9600);
  Serial.println("74HC595 Knight Rider");
}

void loop() {
  digitalWrite(latchPin, LOW);
  SPI.transfer(patterns[i]);
  digitalWrite(latchPin, HIGH);
  delay(120);

  i++;
  if (i > 13) {
    i = 0;
  }
}
