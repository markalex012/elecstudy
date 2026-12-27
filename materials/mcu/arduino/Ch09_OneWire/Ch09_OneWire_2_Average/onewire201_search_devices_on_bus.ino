#include <OneWire.h>

OneWire ds(2);
byte addr[8];

void setup() {
  Serial.begin(9600);
  Serial.println("OneWire search device demo");
}

void loop() {
  ds.reset_search();

  while (ds.search(addr)) {
    int i;
    Serial.print("ROM = ");
    for (i = 0; i < 8; i++) {
      if (addr[i] < 16) {
        Serial.print("0");
      }
      Serial.print(addr[i], HEX);
      Serial.print(" ");
    }
    Serial.println();
  }

  delay(3000);
}
