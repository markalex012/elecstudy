#include <OneWire.h>

OneWire ds(2);
byte addr[8];

void setup() {
  Serial.begin(9600);
}

void loop() {
  int count = 0;

  ds.reset_search();
  while (ds.search(addr)) {
    count++;
  }

  Serial.print("Devices on bus = ");
  Serial.println(count);
  delay(2000);
}
