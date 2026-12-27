void setup() {
  Serial.begin(115200);
  Serial.println("Send one character.");
}

void loop() {
  if (Serial.available()) {
    char c = Serial.read();
    Serial.print("Received: ");
    Serial.println(c);
  }
}
