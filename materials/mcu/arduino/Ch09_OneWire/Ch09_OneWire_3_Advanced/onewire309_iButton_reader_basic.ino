#include <OneWire.h>

OneWire ds(2);
byte addr[8];

void setup() {
  Serial.begin(9600);
  Serial.println("iButton / OneWire ROM reader");
}

void loop() {
  ds.reset_search();

  if (ds.search(addr)) {
    int i;
    Serial.print("Device ROM: ");
    for (i = 0; i < 8; i++) {
      if (addr[i] < 16) {
        Serial.print("0");
      }
      Serial.print(addr[i], HEX);
      Serial.print(" ");
    }
    Serial.println();
  }

  delay(2000);
}
