#include <OneWire.h>
OneWire ds(4);
void setup(){ Serial.begin(115200); byte data[9]; ds.reset(); ds.skip(); ds.write(0x44); delay(800); ds.reset(); ds.skip(); ds.write(0xBE); for(byte i=0;i<9;i++) data[i]=ds.read(); Serial.println(OneWire::crc8(data,8)==data[8] ? "CRC OK" : "CRC FAIL"); }
void loop(){}
