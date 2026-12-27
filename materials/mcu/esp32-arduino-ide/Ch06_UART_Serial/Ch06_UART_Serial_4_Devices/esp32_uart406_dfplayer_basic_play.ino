HardwareSerial MP3(2);
byte playCmd[] = {0x7E,0xFF,0x06,0x03,0x00,0x00,0x01,0xFE,0xF7,0xEF};

void setup() {
  Serial.begin(115200);
  MP3.begin(9600, SERIAL_8N1, 16, 17);
  delay(500);
  MP3.write(playCmd, sizeof(playCmd));
}

void loop() {
}
