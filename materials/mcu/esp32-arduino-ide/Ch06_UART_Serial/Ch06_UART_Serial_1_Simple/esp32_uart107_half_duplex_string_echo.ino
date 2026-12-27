String lineText = "";

void setup() {
  Serial.begin(115200);
  Serial.println("Send a string and press Enter.");
}

void loop() {
  while (Serial.available()) {
    char c = Serial.read();
    if (c == '\n') {
      Serial.print("Echo string: ");
      Serial.println(lineText);
      lineText = "";
    } else if (c != '\r') {
      lineText += c;
    }
  }
}
