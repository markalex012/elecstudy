HardwareSerial DeviceSerial(2);
unsigned long lastPing = 0;

void setup() {
  Serial.begin(115200);
  DeviceSerial.begin(9600, SERIAL_8N1, 16, 17);
}

void loop() {
  if (millis() - lastPing > 2000) {
    DeviceSerial.println("PING");
    lastPing = millis();
  }

  while (DeviceSerial.available()) {
    Serial.write(DeviceSerial.read());
  }
}
