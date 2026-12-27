void setup() {
  Serial.begin(115200);
  Serial.println("Send a character, ESP32 will echo it.");
}

void loop() {
  if (Serial.available()) {
    char c = Serial.read();
    Serial.print("Echo: ");
    Serial.println(c);
  }
}
