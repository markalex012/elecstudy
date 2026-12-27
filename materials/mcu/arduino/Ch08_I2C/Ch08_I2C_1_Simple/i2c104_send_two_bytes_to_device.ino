#include <Wire.h>

const byte deviceAddress = 0x20;

void setup() {
  Serial.begin(9600);
  Wire.begin();
  Serial.println("Send two bytes to I2C device");
}

void loop() {
  Wire.beginTransmission(deviceAddress);
  Wire.write(0x12);
  Wire.write(0x34);
  Wire.endTransmission();

  Serial.println("Sent bytes 0x12 and 0x34");
  delay(1000);
}
