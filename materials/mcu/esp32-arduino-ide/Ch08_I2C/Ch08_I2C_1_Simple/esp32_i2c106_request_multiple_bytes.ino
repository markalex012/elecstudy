#include <Wire.h>
void setup() { Serial.begin(115200); Wire.begin(21, 22); }
void loop() { Wire.requestFrom(0x20, 4); while (Wire.available()) { Serial.print(Wire.read(), HEX); Serial.print(" "); } Serial.println(); delay(800); }
