#include <SPI.h>
#include <MFRC522.h>
#include <ESP32Servo.h>
const int ssPin = 5, rstPin = 27;
MFRC522 rfid(ssPin, rstPin);
Servo myServo;
void setup() { Serial.begin(115200); SPI.begin(18,19,23,ssPin); rfid.PCD_Init(); myServo.attach(26); myServo.write(0); }
void loop() {
  if (!rfid.PICC_IsNewCardPresent() || !rfid.PICC_ReadCardSerial()) return;
  if (rfid.uid.uidByte[0] == 0xDE) myServo.write(180); else myServo.write(0);
  delay(1000);
}
