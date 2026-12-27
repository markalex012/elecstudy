#include <Wire.h>
void setup() { Wire.begin(21, 22); }
void loop() { Wire.beginTransmission(0x20); Wire.write(0x55); Wire.endTransmission(); delay(800); }
