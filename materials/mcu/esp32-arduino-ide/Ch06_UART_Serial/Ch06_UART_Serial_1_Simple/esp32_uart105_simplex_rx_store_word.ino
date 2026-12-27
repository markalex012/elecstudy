String wordText = "";

void setup() {
  Serial.begin(115200);
  Serial.println("Type a word and press Enter.");
}

void loop() {
  while (Serial.available()) {
    char c = Serial.read();
    if (c == '\n') {
      Serial.print("Word: ");
      Serial.println(wordText);
      wordText = "";
    } else if (c != '\r') {
      wordText += c;
    }
  }
}
