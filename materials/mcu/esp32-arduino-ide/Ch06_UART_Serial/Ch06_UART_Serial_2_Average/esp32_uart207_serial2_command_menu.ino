HardwareSerial DeviceSerial(2);

void setup() {
  Serial.begin(115200);
  DeviceSerial.begin(9600, SERIAL_8N1, 16, 17);
  Serial.println("Send 1,2,3 to UART2 device.");
}

void loop() {
  if (Serial.available()) {
    char c = Serial.read();
    DeviceSerial.write(c);
    Serial.print("Forwarded: ");
    Serial.println(c);
  }
}
