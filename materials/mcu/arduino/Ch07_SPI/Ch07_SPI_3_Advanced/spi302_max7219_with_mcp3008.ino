#include <SPI.h>

const int csMax = 10;
const int csAdc = 9;
byte digits[10] = {0x7E, 0x30, 0x6D, 0x79, 0x33, 0x5B, 0x5F, 0x70, 0x7F, 0x7B};

void sendMax(byte reg, byte data) {
  digitalWrite(csMax, LOW);
  SPI.transfer(reg);
  SPI.transfer(data);
  digitalWrite(csMax, HIGH);
}

int readMCP3008(int channel) {
  digitalWrite(csAdc, LOW);
  SPI.transfer(0x01);
  int highByte = SPI.transfer((0x08 | channel) << 4);
  int lowByte = SPI.transfer(0x00);
  digitalWrite(csAdc, HIGH);
  return ((highByte & 0x03) << 8) | lowByte;
}

void setup() {
  pinMode(csMax, OUTPUT);
  pinMode(csAdc, OUTPUT);
  digitalWrite(csMax, HIGH);
  digitalWrite(csAdc, HIGH);
  SPI.begin();
  Serial.begin(9600);

  sendMax(0x0C, 0x01);
  sendMax(0x09, 0x00);
  sendMax(0x0A, 0x08);
  sendMax(0x0B, 0x00);
}

void loop() {
  int value = readMCP3008(0);
  int digit = map(value, 0, 1023, 0, 9);
  sendMax(0x01, digits[digit]);

  Serial.print("ADC=");
  Serial.print(value);
  Serial.print(" Digit=");
  Serial.println(digit);
  delay(300);
}
