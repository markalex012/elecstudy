#include <SPI.h>
const int adcCs = 5;
const int ledA = 2, ledB = 4;
int readMCP3008(byte channel) { digitalWrite(adcCs, LOW); SPI.transfer(0x01); byte highByte = SPI.transfer((0x08 | channel) << 4); byte lowByte = SPI.transfer(0x00); digitalWrite(adcCs, HIGH); return ((highByte & 0x03) << 8) | lowByte; }
void setup() { pinMode(adcCs, OUTPUT); pinMode(ledA, OUTPUT); pinMode(ledB, OUTPUT); SPI.begin(18,19,23,adcCs); }
void loop() { digitalWrite(ledA, readMCP3008(0) > 500); digitalWrite(ledB, readMCP3008(1) > 500); }
