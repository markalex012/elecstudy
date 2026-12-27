#include <SPI.h>
const int latchPin = 5;
byte patterns[] = {0x01,0x02,0x04,0x08,0x10,0x20,0x40,0x80,0x40,0x20,0x10,0x08,0x04,0x02};

void setup() {
  pinMode(latchPin, OUTPUT);
  SPI.begin(18, 19, 23, latchPin);
}

void loop() {
  for (int i = 0; i < 14; i++) {
    digitalWrite(latchPin, LOW);
    SPI.transfer(patterns[i]);
    digitalWrite(latchPin, HIGH);
    delay(120);
  }
}
