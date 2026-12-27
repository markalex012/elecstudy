#include <Wire.h>
#include <RTClib.h>

RTC_DS1307 rtc;
const byte eepromAddress = 0x50;

void writeEEPROM(int memAddress, byte data) {
  Wire.beginTransmission(eepromAddress);
  Wire.write((int)(memAddress >> 8));
  Wire.write((int)(memAddress & 0xFF));
  Wire.write(data);
  Wire.endTransmission();
  delay(10);
}

void setup() {
  Wire.begin();
  rtc.begin();
  Serial.begin(9600);

  DateTime now = rtc.now();
  writeEEPROM(0, now.hour());
  writeEEPROM(1, now.minute());

  Serial.println("Stored time to EEPROM");
}

void loop() {
}
