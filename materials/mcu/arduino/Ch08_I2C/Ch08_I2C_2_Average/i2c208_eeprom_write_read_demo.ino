#include <Wire.h>

const byte eepromAddress = 0x50;

void writeEEPROM(int memAddress, byte data) {
  Wire.beginTransmission(eepromAddress);
  Wire.write((int)(memAddress >> 8));
  Wire.write((int)(memAddress & 0xFF));
  Wire.write(data);
  Wire.endTransmission();
  delay(10);
}

byte readEEPROM(int memAddress) {
  Wire.beginTransmission(eepromAddress);
  Wire.write((int)(memAddress >> 8));
  Wire.write((int)(memAddress & 0xFF));
  Wire.endTransmission();
  Wire.requestFrom(eepromAddress, 1);
  return Wire.read();
}

void setup() {
  Serial.begin(9600);
  Wire.begin();
  writeEEPROM(0, 123);
  Serial.print("Read back = ");
  Serial.println(readEEPROM(0));
}

void loop() {
}
