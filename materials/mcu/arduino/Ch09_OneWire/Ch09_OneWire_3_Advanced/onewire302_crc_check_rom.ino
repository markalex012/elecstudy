#include <OneWire.h>

OneWire ds(2);
byte addr[8];

void setup() {
  Serial.begin(9600);
}

void loop() {
  ds.reset_search();

  if (ds.search(addr)) {
    byte crc = OneWire::crc8(addr, 7);

    Serial.print("CRC calc = ");
    Serial.print(crc, HEX);
    Serial.print("  CRC read = ");
    Serial.println(addr[7], HEX);
  }

  delay(2000);
}
