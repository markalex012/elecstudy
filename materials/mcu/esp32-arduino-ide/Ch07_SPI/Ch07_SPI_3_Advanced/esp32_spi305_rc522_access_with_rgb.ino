#include <SPI.h>
#include <MFRC522.h>
const int ssPin = 5, rstPin = 27;
const int redPin = 2, greenPin = 4;
MFRC522 rfid(ssPin, rstPin);
void setup() { pinMode(redPin, OUTPUT); pinMode(greenPin, OUTPUT); SPI.begin(18,19,23,ssPin); rfid.PCD_Init(); }
void loop() {
  if (!rfid.PICC_IsNewCardPresent() || !rfid.PICC_ReadCardSerial()) return;
  bool ok = rfid.uid.uidByte[0] == 0xDE;
  digitalWrite(greenPin, ok); digitalWrite(redPin, !ok);
  delay(700);
}
