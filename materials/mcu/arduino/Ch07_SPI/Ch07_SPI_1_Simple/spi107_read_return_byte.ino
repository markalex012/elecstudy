#include <SPI.h>

byte receivedValue = 0;

void setup() {
  Serial.begin(9600);
  SPI.begin();
  Serial.println("SPI read return byte");
}

void loop() {
  receivedValue = SPI.transfer(0x00);
  Serial.print("Received byte = ");
  Serial.println(receivedValue);
  delay(1000);
}
