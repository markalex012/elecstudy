#include <Wire.h>

const byte pcfAddress = 0x20;
byte value = 0x01;

void setup() {
  Serial.begin(9600);
  Wire.begin();
  Serial.println("PCF8574 output demo");
}

void loop() {
  Wire.beginTransmission(pcfAddress);
  Wire.write(value);
  Wire.endTransmission();

  Serial.print("Sent output byte = ");
  Serial.println(value, BIN);

  value = value << 1;
  if (value == 0) {
    value = 0x01;
  }

  delay(300);
}
