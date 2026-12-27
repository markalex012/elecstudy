HardwareSerial BT(2);

void setup() {
  Serial.begin(115200);
  BT.begin(9600, SERIAL_8N1, 16, 17);
}

void loop() {
  while (Serial.available()) BT.write(Serial.read());
  while (BT.available()) Serial.write(BT.read());
}
