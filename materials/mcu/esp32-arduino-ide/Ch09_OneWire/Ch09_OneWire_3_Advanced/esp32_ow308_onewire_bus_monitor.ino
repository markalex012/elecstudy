#include <OneWire.h>
OneWire ds(4);
void setup(){ Serial.begin(115200); }
void loop(){ byte addr[8]; int count=0; ds.reset_search(); while(ds.search(addr)) count++; Serial.print("Devices: "); Serial.println(count); delay(2000); }
