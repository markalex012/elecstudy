#include <OneWire.h>

OneWire ds(2);
byte data[9];

void setup() {
  Serial.begin(9600);
}

void loop() {
  int i;

  ds.reset();
  ds.skip();
  ds.write(0x44);
  delay(750);

  ds.reset();
  ds.skip();
  ds.write(0xBE);

  for (i = 0; i < 9; i++) {
    data[i] = ds.read();
  }

  Serial.print("Scratchpad: ");
  for (i = 0; i < 9; i++) {
    Serial.print(data[i], HEX);
    Serial.print(" ");
  }
  Serial.println();
  delay(1500);
}
