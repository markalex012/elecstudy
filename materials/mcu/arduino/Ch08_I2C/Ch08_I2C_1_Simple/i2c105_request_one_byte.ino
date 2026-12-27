#include <Wire.h>

const byte deviceAddress = 0x20;

void setup() {
  Serial.begin(9600);
  Wire.begin();
  Serial.println("Request one byte from I2C device");
}

void loop() {
  Wire.requestFrom(deviceAddress, (byte)1);

  if (Wire.available()) {
    byte value = Wire.read();
    Serial.print("Received byte = ");
    Serial.println(value);
  }

  delay(1000);
}
