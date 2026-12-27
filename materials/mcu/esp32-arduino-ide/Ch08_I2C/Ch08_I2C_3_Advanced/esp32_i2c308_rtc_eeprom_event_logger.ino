#include <Wire.h>
#include <RTClib.h>
RTC_DS1307 rtc;
void writeByte(int addr, byte value){ Wire.beginTransmission(0x50); Wire.write(addr); Wire.write(value); Wire.endTransmission(); delay(10); }
void setup(){ Wire.begin(21,22); rtc.begin(); DateTime now=rtc.now(); writeByte(0, now.hour()); writeByte(1, now.minute()); }
void loop(){}
