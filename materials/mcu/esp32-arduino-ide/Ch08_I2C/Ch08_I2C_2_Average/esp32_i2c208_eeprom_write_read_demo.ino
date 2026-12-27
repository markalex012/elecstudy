#include <Wire.h>
void setup(){ Serial.begin(115200); Wire.begin(21,22); Wire.beginTransmission(0x50); Wire.write(0x00); Wire.write(0x42); Wire.endTransmission(); delay(10); Wire.beginTransmission(0x50); Wire.write(0x00); Wire.endTransmission(); Wire.requestFrom(0x50,1); if(Wire.available()) Serial.println(Wire.read(), HEX); }
void loop(){}
