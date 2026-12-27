#include <SPI.h>

const int csPin = 10;

int readMCP3008(int channel) {
  digitalWrite(csPin, LOW);
  SPI.transfer(0x01);
  int highByte = SPI.transfer((0x08 | channel) << 4);
  int lowByte = SPI.transfer(0x00);
  digitalWrite(csPin, HIGH);
  return ((highByte & 0x03) << 8) | lowByte;
}

void setup() {
  pinMode(csPin, OUTPUT);
  digitalWrite(csPin, HIGH);
  SPI.begin();
  Serial.begin(9600);
  Serial.println("MCP3008 channel 0 reader");
}

void loop() {
  int value = readMCP3008(0);
  Serial.print("CH0 = ");
  Serial.println(value);
  delay(300);
}
