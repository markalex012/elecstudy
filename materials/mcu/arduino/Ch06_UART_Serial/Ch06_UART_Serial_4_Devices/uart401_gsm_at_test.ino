#include <SoftwareSerial.h>

SoftwareSerial gsm(10, 11);

void setup() {
  Serial.begin(9600);
  gsm.begin(9600);
  Serial.println("GSM AT test started");

  gsm.println("AT");
}

void loop() {
  if (gsm.available()) {
    Serial.write(gsm.read());
  }

  if (Serial.available()) {
    gsm.write(Serial.read());
  }
}
