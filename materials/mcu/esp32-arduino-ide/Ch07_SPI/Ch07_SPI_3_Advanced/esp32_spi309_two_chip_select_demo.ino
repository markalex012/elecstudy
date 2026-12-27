#include <SPI.h>
const int cs1 = 5, cs2 = 27;
void setup() { pinMode(cs1, OUTPUT); pinMode(cs2, OUTPUT); SPI.begin(18,19,23,cs1); }
void loop() {
  digitalWrite(cs1, LOW); SPI.transfer(0xAA); digitalWrite(cs1, HIGH);
  delay(200);
  digitalWrite(cs2, LOW); SPI.transfer(0x55); digitalWrite(cs2, HIGH);
  delay(400);
}
