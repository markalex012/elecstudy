const String passwordText = "1234";

void setup() {
  Serial.begin(115200);
  Serial.println("Enter password:");
}

void loop() {
  if (Serial.available()) {
    String line = Serial.readStringUntil('\n');
    line.trim();
    Serial.println(line == passwordText ? "ACCESS GRANTED" : "ACCESS DENIED");
  }
}
