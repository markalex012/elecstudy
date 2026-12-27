String userName;

void setup() {
  Serial.begin(9600);
  Serial.println("Write your name and press Enter.");
}

void loop() {
  if (Serial.available() > 0) {
    userName = Serial.readStringUntil('\n');
    userName.trim();

    Serial.print("Hello, ");
    Serial.print(userName);
    Serial.println("!");
  }
}
