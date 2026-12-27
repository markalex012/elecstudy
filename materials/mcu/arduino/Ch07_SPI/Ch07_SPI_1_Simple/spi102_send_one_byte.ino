#include <SPI.h>

void setup() {
  Serial.begin(9600);
  SPI.begin();
  Serial.println("SPI send one byte");
}

void loop() {
  SPI.transfer(0x55);
  Serial.println("Sent 0x55");
  delay(1000);
}
