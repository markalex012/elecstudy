#include <Wire.h>

byte address;

void setup() {
  Serial.begin(9600);
  Wire.begin();
  Serial.println("I2C scanner started");

  for (address = 1; address < 127; address++) {
    Wire.beginTransmission(address);
    if (Wire.endTransmission() == 0) {
      Serial.print("Found I2C device at 0x");
      Serial.println(address, HEX);
    }
  }
}

void loop() {
}
