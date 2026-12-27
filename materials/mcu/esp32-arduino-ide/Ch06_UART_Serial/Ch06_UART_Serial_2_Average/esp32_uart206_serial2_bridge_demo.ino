HardwareSerial DeviceSerial(2);

void setup() {
  Serial.begin(115200);
  DeviceSerial.begin(9600, SERIAL_8N1, 16, 17);
  Serial.println("Type in Serial Monitor. Data goes to UART2.");
}

void loop() {
  while (Serial.available()) {
    DeviceSerial.write(Serial.read());
  }
  while (DeviceSerial.available()) {
    Serial.write(DeviceSerial.read());
  }
}
