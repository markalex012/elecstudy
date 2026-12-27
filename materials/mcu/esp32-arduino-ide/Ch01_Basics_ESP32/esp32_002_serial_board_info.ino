void setup() {
  Serial.begin(115200);
  Serial.println("ESP32 board info");
  Serial.print("CPU frequency = ");
  Serial.print(getCpuFrequencyMhz());
  Serial.println(" MHz");
  Serial.print("Flash size = ");
  Serial.print(ESP.getFlashChipSize() / 1024 / 1024);
  Serial.println(" MB");
}

void loop() {
}
