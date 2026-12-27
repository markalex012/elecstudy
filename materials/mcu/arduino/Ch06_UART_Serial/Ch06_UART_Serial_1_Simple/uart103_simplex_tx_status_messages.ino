void setup() {
  Serial.begin(9600);
  Serial.println("Simplex TX status messages");
}

void loop() {
  Serial.println("System check...");
  delay(700);
  Serial.println("Power OK");
  delay(700);
  Serial.println("Sensors OK");
  delay(700);
  Serial.println("System ready");
  delay(1200);
}
