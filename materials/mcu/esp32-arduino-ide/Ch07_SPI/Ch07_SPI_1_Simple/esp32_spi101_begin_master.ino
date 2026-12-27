#include <SPI.h>

void setup() {
  Serial.begin(115200);
  SPI.begin(18, 19, 23, 5);
  Serial.println("SPI master started");
}

void loop() {
}
