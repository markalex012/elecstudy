void setup() {
  Serial.begin(115200);
}

void loop() {
  Serial.println("System check...");
  delay(600);
  Serial.println("UART running");
  delay(600);
  Serial.println("Waiting for next step");
  delay(1200);
}
