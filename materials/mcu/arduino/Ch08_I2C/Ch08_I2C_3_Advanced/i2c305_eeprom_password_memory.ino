#include <Wire.h>

const byte eepromAddress = 0x50;
byte password[4] = {1, 2, 3, 4};
byte readBack[4];
int i;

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

  for (i = 0; i < 4; i++) {
    writeEEPROM(i, password[i]);
  }

  for (i = 0; i < 4; i++) {
    readBack[i] = readEEPROM(i);
  }

  Serial.print("Password in EEPROM = ");
  for (i = 0; i < 4; i++) {
    Serial.print(readBack[i]);
  }
  Serial.println();
}

void loop() {
}
