#include <OneWire.h>

OneWire ds(2);
byte addr[8];

void setup() {
  Serial.begin(9600);
}

void loop() {
  ds.reset_search();

  while (ds.search(addr)) {
    Serial.print("Family code = 0x");
    Serial.println(addr[0], HEX);
  }

  delay(3000);
}
