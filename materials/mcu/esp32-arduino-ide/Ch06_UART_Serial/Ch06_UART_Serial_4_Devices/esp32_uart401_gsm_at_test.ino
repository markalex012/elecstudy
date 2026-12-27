HardwareSerial GSM(2);

void setup() {
  Serial.begin(115200);
  GSM.begin(9600, SERIAL_8N1, 16, 17);
  GSM.println("AT");
}

void loop() {
  while (GSM.available()) Serial.write(GSM.read());
}
