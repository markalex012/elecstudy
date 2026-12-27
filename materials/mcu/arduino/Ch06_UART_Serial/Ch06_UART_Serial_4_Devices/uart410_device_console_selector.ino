#include <SoftwareSerial.h>

SoftwareSerial device(10, 11);
char mode = 'g';

void setup() {
  Serial.begin(9600);
  device.begin(9600);
  Serial.println("Device console selector");
  Serial.println("Type g for GSM, e for ESP, b for Bluetooth-style pass-through");
}

void loop() {
  if (Serial.available()) {
    char c = Serial.read();

    if (c == 'g' || c == 'e' || c == 'b') {
      mode = c;
      Serial.print("Mode changed to ");
      Serial.println(mode);
    } else {
      device.write(c);
    }
  }

  if (device.available()) {
    Serial.write(device.read());
  }
}
