#include <SPI.h>
const int csPin = 5;
const char textValue[] = "ESP32";

void setup() {
  pinMode(csPin, OUTPUT);
  digitalWrite(csPin, HIGH);
  SPI.begin(18, 19, 23, csPin);
}

void loop() {
  digitalWrite(csPin, LOW);
  for (int i = 0; textValue[i] != 0; i++) SPI.transfer(textValue[i]);
  digitalWrite(csPin, HIGH);
  delay(1200);
}
