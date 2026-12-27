#include <OneWire.h>
OneWire ds(4);
void setup(){ Serial.begin(115200); byte addr[8]; ds.reset_search(); while(ds.search(addr)){ Serial.print("Family code: "); Serial.println(addr[0],HEX); } }
void loop(){}
