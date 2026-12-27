char data;

void setup() {
  Serial.begin(9600);
  Serial.println("Half duplex: type a character and get echo.");
}

void loop() {
  if (Serial.available() > 0) {
    data = Serial.read();
    Serial.print("Echo: ");
    Serial.println(data);
  }
}
