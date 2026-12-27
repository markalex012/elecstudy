#include <Wire.h>

const byte deviceAddress = 0x20;

void setup() {
  Serial.begin(9600);
  Wire.begin();
  Serial.println("Send one byte to I2C device");
}

void loop() {
  Wire.beginTransmission(deviceAddress);
  Wire.write(0x55);
  Wire.endTransmission();

  Serial.println("Sent 0x55");
  delay(1000);
}
