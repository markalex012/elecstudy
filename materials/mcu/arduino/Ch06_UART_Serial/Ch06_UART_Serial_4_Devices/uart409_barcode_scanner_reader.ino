#include <SoftwareSerial.h>

SoftwareSerial scanner(10, 11);
String code = "";

void setup() {
  Serial.begin(9600);
  scanner.begin(9600);
  Serial.println("Barcode scanner reader");
}

void loop() {
  while (scanner.available()) {
    char c = scanner.read();

    if (c == '\r' || c == '\n') {
      if (code.length() > 0) {
        Serial.print("Barcode = ");
        Serial.println(code);
        code = "";
      }
    } else {
      code += c;
    }
  }
}
