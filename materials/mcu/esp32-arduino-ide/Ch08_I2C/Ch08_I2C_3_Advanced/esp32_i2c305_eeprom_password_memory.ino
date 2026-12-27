#include <Wire.h>
void writeByte(int addr, byte value){ Wire.beginTransmission(0x50); Wire.write(addr); Wire.write(value); Wire.endTransmission(); delay(10); }
byte readByte(int addr){ Wire.beginTransmission(0x50); Wire.write(addr); Wire.endTransmission(); Wire.requestFrom(0x50,1); return Wire.available() ? Wire.read() : 0; }
void setup(){ Serial.begin(115200); Wire.begin(21,22); writeByte(0,1); writeByte(1,2); writeByte(2,3); writeByte(3,4); for(int i=0;i<4;i++) Serial.println(readByte(i)); }
void loop(){}
