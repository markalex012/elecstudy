#include <SoftwareSerial.h>

SoftwareSerial rfid(10, 11);
String tag = "";

void setup() {
  Serial.begin(9600);
  rfid.begin(9600);
  Serial.println("RFID EM-18 reader");
}

void loop() {
  while (rfid.available()) {
    char c = rfid.read();

    if (c == '\r' || c == '\n') {
      if (tag.length() > 0) {
        Serial.print("RFID tag = ");
        Serial.println(tag);
        tag = "";
      }
    } else {
      tag += c;
    }
  }
}
