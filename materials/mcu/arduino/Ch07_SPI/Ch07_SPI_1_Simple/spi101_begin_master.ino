#include <SPI.h>

void setup() {
  Serial.begin(9600);
  SPI.begin();
  Serial.println("SPI master started");
}

void loop() {
}
