#include <SPI.h>

const int latchPin = 10;
byte counter = 0;

void setup() {
  Serial.begin(9600);
  pinMode(latchPin, OUTPUT);
  SPI.begin();
  Serial.println("74HC595 binary counter using SPI");
}

void loop() {
  digitalWrite(latchPin, LOW);
  SPI.transfer(counter);
  digitalWrite(latchPin, HIGH);

  Serial.print("Counter byte = ");
  Serial.println(counter);
  counter++;
  delay(500);
}
