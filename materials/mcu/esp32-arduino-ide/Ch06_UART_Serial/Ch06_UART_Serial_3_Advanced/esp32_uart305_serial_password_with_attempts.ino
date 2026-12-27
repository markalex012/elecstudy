const String passwordText = "2468";
int attempts = 3;

void setup() {
  Serial.begin(115200);
  Serial.println("Password with 3 attempts.");
}

void loop() {
  if (Serial.available() && attempts > 0) {
    String line = Serial.readStringUntil('\n');
    line.trim();
    if (line == passwordText) {
      Serial.println("UNLOCKED");
      attempts = 3;
    } else {
      attempts--;
      Serial.print("Wrong. Left: ");
      Serial.println(attempts);
    }
  }
}
