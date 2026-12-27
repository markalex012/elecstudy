#include <SPI.h>
const int csPin = 5;
int readMCP3008(byte channel) {
  digitalWrite(csPin, LOW);
  SPI.transfer(0x01);
  byte highByte = SPI.transfer((0x08 | channel) << 4);
  byte lowByte = SPI.transfer(0x00);
  digitalWrite(csPin, HIGH);
  return ((highByte & 0x03) << 8) | lowByte;
}
void setup() { Serial.begin(115200); pinMode(csPin, OUTPUT); SPI.begin(18, 19, 23, csPin); }
void loop() { int a = readMCP3008(0); int b = readMCP3008(1); Serial.print(a); Serial.print(" "); Serial.println(b); delay(300); }
