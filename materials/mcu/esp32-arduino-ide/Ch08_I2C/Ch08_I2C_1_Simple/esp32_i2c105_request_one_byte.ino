#include <Wire.h>
void setup() { Serial.begin(115200); Wire.begin(21, 22); }
void loop() { Wire.requestFrom(0x20, 1); if (Wire.available()) Serial.println(Wire.read(), HEX); delay(700); }
