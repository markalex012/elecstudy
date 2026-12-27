HardwareSerial GPS(2);
String lineText = "";

void setup() {
  Serial.begin(115200);
  GPS.begin(9600, SERIAL_8N1, 16, 17);
}

void loop() {
  while (GPS.available()) {
    char c = GPS.read();
    if (c == '\n') {
      if (lineText.startsWith("$GPRMC")) Serial.println(lineText);
      lineText = "";
    } else if (c != '\r') {
      lineText += c;
    }
  }
}
