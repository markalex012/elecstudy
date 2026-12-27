#include <SPI.h>
#include <MFRC522.h>
const int ssPin = 5;
const int rstPin = 27;
MFRC522 rfid(ssPin, rstPin);
void setup() { Serial.begin(115200); SPI.begin(18,19,23,ssPin); rfid.PCD_Init(); }
void loop() {
  if (!rfid.PICC_IsNewCardPresent()) return;
  if (!rfid.PICC_ReadCardSerial()) return;
  if (rfid.uid.uidByte[0] == 0xDE) Serial.println("Access allowed");
  else Serial.println("Access denied");
  delay(700);
}
