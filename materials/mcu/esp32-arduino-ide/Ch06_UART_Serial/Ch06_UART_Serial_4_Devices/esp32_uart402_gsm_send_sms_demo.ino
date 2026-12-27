HardwareSerial GSM(2);

void setup() {
  Serial.begin(115200);
  GSM.begin(9600, SERIAL_8N1, 16, 17);
  GSM.println("AT+CMGF=1");
  delay(500);
  GSM.println("AT+CMGS=\"+123456789\"");
  delay(500);
  GSM.print("Hello from ESP32");
  GSM.write(26);
}

void loop() {
  while (GSM.available()) Serial.write(GSM.read());
}
