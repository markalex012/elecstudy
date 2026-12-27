HardwareSerial RFID(2);
String cardText = "";

void setup() {
  Serial.begin(115200);
  RFID.begin(9600, SERIAL_8N1, 16, 17);
}

void loop() {
  while (RFID.available()) {
    char c = RFID.read();
    if (c == '\n' || c == '\r') {
      if (cardText.length() > 0) {
        Serial.println(cardText);
        cardText = "";
      }
    } else {
      cardText += c;
    }
  }
}
