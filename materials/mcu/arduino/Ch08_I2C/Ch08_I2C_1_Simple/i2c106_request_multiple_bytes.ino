#include <Wire.h>

const byte deviceAddress = 0x20;

void setup() {
  Serial.begin(9600);
  Wire.begin();
  Serial.println("Request multiple bytes from I2C device");
}

void loop() {
  Wire.requestFrom(deviceAddress, (byte)4);

  while (Wire.available()) {
    byte value = Wire.read();
    Serial.print("Byte = ");
    Serial.println(value);
  }

  delay(1000);
}
