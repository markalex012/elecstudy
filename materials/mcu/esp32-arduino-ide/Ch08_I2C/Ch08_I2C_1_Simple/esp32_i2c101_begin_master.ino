#include <Wire.h>
void setup() { Serial.begin(115200); Wire.begin(21, 22); Serial.println("I2C master started"); }
void loop() {}
