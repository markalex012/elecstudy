#include <SoftwareSerial.h>

SoftwareSerial gps(10, 11);
String line = "";

void setup() {
  Serial.begin(9600);
  gps.begin(9600);
  Serial.println("GPS GPRMC detector");
}

void loop() {
  while (gps.available()) {
    char c = gps.read();

    if (c == '\n') {
      line.trim();

      if (line.startsWith("$GPRMC")) {
        Serial.print("RMC sentence: ");
        Serial.println(line);
      }

      line = "";
    } else {
      line += c;
    }
  }
}
