#include <Wire.h>
void setup(){ Serial.begin(115200); Wire.begin(21,22); }
void loop(){ if(Serial.available()){ int value=Serial.parseInt(); Wire.beginTransmission(0x20); Wire.write(value); Wire.endTransmission(); } }
