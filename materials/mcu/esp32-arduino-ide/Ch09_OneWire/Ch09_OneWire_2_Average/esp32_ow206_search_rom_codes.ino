#include <OneWire.h>
OneWire ds(4);
void setup(){ Serial.begin(115200); byte addr[8]; ds.reset_search(); while(ds.search(addr)){ for(byte i=0;i<8;i++){ Serial.print(addr[i],HEX); Serial.print(" "); } Serial.println(); } }
void loop(){}
