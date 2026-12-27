#include <SoftwareSerial.h>

SoftwareSerial gps(10, 11);

void setup() {
  Serial.begin(9600);
  gps.begin(9600);
  Serial.println("GPS raw NMEA monitor");
}

void loop() {
  if (gps.available()) {
    Serial.write(gps.read());
  }
}
