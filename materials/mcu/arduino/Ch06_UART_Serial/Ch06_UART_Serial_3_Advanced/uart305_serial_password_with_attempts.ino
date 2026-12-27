String text;
String secret = "4321";
int attempts = 0;

void setup() {
  Serial.begin(9600);
  Serial.println("Enter password. You have 3 attempts.");
}

void loop() {
  if (Serial.available() > 0) {
    text = Serial.readStringUntil('\n');
    text.trim();

    if (text == secret) {
      Serial.println("Access granted");
      attempts = 0;
    } else {
      attempts++;
      Serial.print("Wrong password. Attempt ");
      Serial.println(attempts);

      if (attempts >= 3) {
        Serial.println("System locked");
      }
    }
  }
}
