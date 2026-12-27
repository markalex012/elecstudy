#include <Wire.h>

byte address;

void setup() {
  Serial.begin(9600);
  Wire.begin();
  Serial.println("Detailed I2C scan report");
}

void loop() {
  for (address = 1; address < 127; address++) {
    Wire.beginTransmission(address);
    if (Wire.endTransmission() == 0) {
      Serial.print("I2C device found at 0x");
      Serial.println(address, HEX);
    }
  }

  Serial.println("Scan complete");
  delay(3000);
}
