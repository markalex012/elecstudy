#include <Wire.h>

const byte pcfAddress = 0x20;

void setup() {
  Serial.begin(9600);
  Wire.begin();
  Serial.println("PCF8574 input reader");
}

void loop() {
  Wire.requestFrom(pcfAddress, (byte)1);

  if (Wire.available()) {
    byte value = Wire.read();
    Serial.print("PCF input byte = ");
    Serial.println(value, BIN);
  }

  delay(300);
}
