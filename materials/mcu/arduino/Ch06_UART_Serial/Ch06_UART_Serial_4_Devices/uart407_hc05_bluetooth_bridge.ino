#include <SoftwareSerial.h>

SoftwareSerial bt(10, 11);

void setup() {
  Serial.begin(9600);
  bt.begin(9600);
  Serial.println("HC-05 Bluetooth bridge");
}

void loop() {
  if (bt.available()) {
    Serial.write(bt.read());
  }

  if (Serial.available()) {
    bt.write(Serial.read());
  }
}
