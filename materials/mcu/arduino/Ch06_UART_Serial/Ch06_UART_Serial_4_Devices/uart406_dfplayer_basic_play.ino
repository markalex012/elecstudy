#include <SoftwareSerial.h>

SoftwareSerial mp3(10, 11);

void sendCommand(byte cmd, byte p1, byte p2) {
  byte packet[10] = {0x7E, 0xFF, 0x06, cmd, 0x00, p1, p2, 0x00, 0x00, 0xEF};
  int checksum = 0 - (0xFF + 0x06 + cmd + 0x00 + p1 + p2);
  packet[7] = (checksum >> 8) & 0xFF;
  packet[8] = checksum & 0xFF;

  for (int i = 0; i < 10; i++) {
    mp3.write(packet[i]);
  }
}

void setup() {
  Serial.begin(9600);
  mp3.begin(9600);
  Serial.println("DFPlayer basic play demo");

  sendCommand(0x06, 0x00, 20);
  delay(500);
  sendCommand(0x03, 0x00, 1);
}

void loop() {
}
