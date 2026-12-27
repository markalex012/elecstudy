#include <SPI.h>

byte value = 0;

void setup() {
  Serial.begin(9600);
  SPI.begin();
  Serial.println("SPI counter byte");
}

void loop() {
  SPI.transfer(value);
  Serial.print("Sent byte = ");
  Serial.println(value);
  value++;
  delay(800);
}
