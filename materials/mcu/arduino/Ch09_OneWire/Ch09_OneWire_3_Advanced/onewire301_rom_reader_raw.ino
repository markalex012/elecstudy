#include <OneWire.h>

OneWire ds(2);

void setup() {
  Serial.begin(9600);
}

void loop() {
  byte data[8];
  int i;

  if (!ds.reset()) {
    Serial.println("No OneWire device found");
    delay(1000);
    return;
  }

  ds.write(0x33);

  for (i = 0; i < 8; i++) {
    data[i] = ds.read();
  }

  Serial.print("ROM code: ");
  for (i = 0; i < 8; i++) {
    Serial.print(data[i], HEX);
    Serial.print(" ");
  }
  Serial.println();
  delay(2000);
}
