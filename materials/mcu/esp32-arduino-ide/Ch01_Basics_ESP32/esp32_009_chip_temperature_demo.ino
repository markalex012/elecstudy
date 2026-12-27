void setup() {
  Serial.begin(115200);
  Serial.println("ESP32 chip temperature demo");
}

void loop() {
  Serial.print("Chip temperature = ");
  Serial.print(temperatureRead());
  Serial.println(" C");
  delay(1500);
}
