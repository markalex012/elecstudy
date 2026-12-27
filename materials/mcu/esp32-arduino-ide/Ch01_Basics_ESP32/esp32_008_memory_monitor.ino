void setup() {
  Serial.begin(115200);
  Serial.println("ESP32 memory monitor");
}

void loop() {
  Serial.print("Free heap = ");
  Serial.println(ESP.getFreeHeap());
  delay(1500);
}
