#include <SPI.h>
const int maxCs = 5;
void sendCmd(byte reg, byte data) { digitalWrite(maxCs, LOW); SPI.transfer(reg); SPI.transfer(data); digitalWrite(maxCs, HIGH); }
void setup() { pinMode(maxCs, OUTPUT); SPI.begin(18,19,23,maxCs); sendCmd(0x0C,1); sendCmd(0x09,0); sendCmd(0x0B,7); sendCmd(0x0A,8); }
void loop() { for (int row = 1; row <= 8; row++) sendCmd(row, 0xFF >> (8 - row)); delay(400); }
