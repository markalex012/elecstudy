#include <SPI.h>
const int csPin = 5;

void setup() {
  Serial.begin(115200);
  pinMode(csPin, OUTPUT);
  digitalWrite(csPin, HIGH);
  SPI.begin(18, 19, 23, csPin);
}

void loop() {
  SPI.beginTransaction(SPISettings(1000000, MSBFIRST, SPI_MODE0));
  digitalWrite(csPin, LOW);
  SPI.transfer(0xAA);
  digitalWrite(csPin, HIGH);
  SPI.endTransaction();
  Serial.println("Byte sent");
  delay(700);
}
