HardwareSerial DevicePort(2);

void setup() {
  Serial.begin(115200);
  DevicePort.begin(9600, SERIAL_8N1, 16, 17);
  Serial.println("Use monitor as a simple device console.");
}

void loop() {
  while (Serial.available()) DevicePort.write(Serial.read());
  while (DevicePort.available()) Serial.write(DevicePort.read());
}
