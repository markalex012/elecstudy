char data;

void setup() {
  Serial.begin(9600);
  Serial.println("Type one character in Serial Monitor.");
}

void loop() {
  if (Serial.available() > 0) {
    data = Serial.read();

    Serial.print("You sent: ");
    Serial.println(data);
  }
}
