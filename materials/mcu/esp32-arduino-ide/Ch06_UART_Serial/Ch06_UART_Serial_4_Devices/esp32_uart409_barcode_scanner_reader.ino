HardwareSerial Scanner(2);
String codeText = "";

void setup() {
  Serial.begin(115200);
  Scanner.begin(9600, SERIAL_8N1, 16, 17);
}

void loop() {
  while (Scanner.available()) {
    char c = Scanner.read();
    if (c == '\n' || c == '\r') {
      if (codeText.length() > 0) {
        Serial.print("Barcode: ");
        Serial.println(codeText);
        codeText = "";
      }
    } else {
      codeText += c;
    }
  }
}
