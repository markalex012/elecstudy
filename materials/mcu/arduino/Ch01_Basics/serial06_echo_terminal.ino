char data;

void setup() {
  Serial.begin(9600);
  Serial.println("Echo mode is ready.");
  Serial.println("Every character you type will come back.");
}

void loop() {
  if (Serial.available() > 0) {
    data = Serial.read();
    Serial.write(data);
  }
}
