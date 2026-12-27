String password;
String secret = "2468";

void setup() {
  Serial.begin(9600);
  Serial.println("Enter password and press Enter.");
}

void loop() {
  if (Serial.available() > 0) {
    password = Serial.readStringUntil('\n');
    password.trim();

    if (password == secret) {
      Serial.println("Password correct");
    } else {
      Serial.println("Password wrong");
    }
  }
}
