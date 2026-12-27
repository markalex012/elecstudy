#include <SPI.h>
const int csPin = 5;
void sendCmd(byte reg, byte data) { digitalWrite(csPin, LOW); SPI.transfer(reg); SPI.transfer(data); digitalWrite(csPin, HIGH); }
void setup() { pinMode(csPin, OUTPUT); SPI.begin(18, 19, 23, csPin); sendCmd(0x0C,1); sendCmd(0x09,0xFF); sendCmd(0x0B,7); sendCmd(0x0A,8); }
void loop() { for (int i = 0; i < 10; i++) { sendCmd(1, i); delay(400); } }
