void setup() {
  Serial.begin(115200);
  Serial.println("ESP32 uptime monitor");
}

void loop() {
  Serial.print("Millis = ");
  Serial.println(millis());
  delay(1000);
}
