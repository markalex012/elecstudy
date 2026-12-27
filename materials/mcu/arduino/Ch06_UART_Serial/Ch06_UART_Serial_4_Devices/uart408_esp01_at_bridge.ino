#include <SoftwareSerial.h>

SoftwareSerial esp(10, 11);

void setup() {
  Serial.begin(9600);
  esp.begin(9600);
  Serial.println("ESP-01 AT bridge");
  esp.println("AT");
}

void loop() {
  if (esp.available()) {
    Serial.write(esp.read());
  }

  if (Serial.available()) {
    esp.write(Serial.read());
  }
}
