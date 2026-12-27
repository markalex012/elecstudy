#include <SPI.h>
const int maxCs = 5;
const int adcCs = 27;
void sendCmd(byte reg, byte data) { digitalWrite(maxCs, LOW); SPI.transfer(reg); SPI.transfer(data); digitalWrite(maxCs, HIGH); }
int readMCP3008(byte channel) { digitalWrite(adcCs, LOW); SPI.transfer(0x01); byte highByte = SPI.transfer((0x08 | channel) << 4); byte lowByte = SPI.transfer(0x00); digitalWrite(adcCs, HIGH); return ((highByte & 0x03) << 8) | lowByte; }
void setup() { pinMode(maxCs, OUTPUT); pinMode(adcCs, OUTPUT); SPI.begin(18,19,23,maxCs); sendCmd(0x0C,1); sendCmd(0x09,0xFF); sendCmd(0x0B,7); sendCmd(0x0A,8); }
void loop() { int value = map(readMCP3008(0), 0, 1023, 0, 9); sendCmd(1, value); delay(300); }
