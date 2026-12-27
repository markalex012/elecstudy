char data;

void setup() {
  Serial.begin(9600);
  Serial.println("Simplex RX: type one character.");
}

void loop() {
  if (Serial.available() > 0) {
    data = Serial.read();
  }
}
