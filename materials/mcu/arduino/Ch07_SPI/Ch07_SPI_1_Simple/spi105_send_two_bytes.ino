#include <SPI.h>

const int ssPin = 10;

void setup() {
  Serial.begin(9600);
  pinMode(ssPin, OUTPUT);
  digitalWrite(ssPin, HIGH);
  SPI.begin();
  Serial.println("SPI send two bytes");
}

void loop() {
  digitalWrite(ssPin, LOW);
  SPI.transfer(0x12);
  SPI.transfer(0x34);
  digitalWrite(ssPin, HIGH);

  Serial.println("Sent 0x12 and 0x34");
  delay(1000);
}
