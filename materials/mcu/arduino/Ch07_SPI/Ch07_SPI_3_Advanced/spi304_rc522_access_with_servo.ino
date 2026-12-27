#include <SPI.h>
#include <MFRC522.h>
#include <Servo.h>

const int ssPin = 10;
const int rstPin = 9;
MFRC522 rfid(ssPin, rstPin);
Servo gateServo;

void setup() {
  Serial.begin(9600);
  SPI.begin();
  rfid.PCD_Init();
  gateServo.attach(6);
  gateServo.write(0);
  Serial.println("RC522 access with servo gate");
}

void loop() {
  if (!rfid.PICC_IsNewCardPresent()) {
    return;
  }

  if (!rfid.PICC_ReadCardSerial()) {
    return;
  }

  if (rfid.uid.uidByte[0] == 0xDE) {
    gateServo.write(180);
    Serial.println("Access granted, gate open");
  } else {
    gateServo.write(0);
    Serial.println("Access denied, gate closed");
  }

  delay(1500);
}
