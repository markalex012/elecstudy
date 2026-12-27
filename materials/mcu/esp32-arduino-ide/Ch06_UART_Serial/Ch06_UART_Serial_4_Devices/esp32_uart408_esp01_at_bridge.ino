HardwareSerial ESP01(2);

void setup() {
  Serial.begin(115200);
  ESP01.begin(115200, SERIAL_8N1, 16, 17);
}

void loop() {
  while (Serial.available()) ESP01.write(Serial.read());
  while (ESP01.available()) Serial.write(ESP01.read());
}
