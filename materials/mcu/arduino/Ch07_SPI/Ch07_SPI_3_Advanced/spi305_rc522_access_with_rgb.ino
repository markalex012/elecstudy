#include <SPI.h>
#include <MFRC522.h>

const int ssPin = 10;
const int rstPin = 9;
const int redPin = 3;
const int greenPin = 5;
MFRC522 rfid(ssPin, rstPin);

void setup() {
  pinMode(redPin, OUTPUT);
  pinMode(greenPin, OUTPUT);
  Serial.begin(9600);
  SPI.begin();
  rfid.PCD_Init();
  Serial.println("RC522 access with RGB indicator");
}

void loop() {
  if (!rfid.PICC_IsNewCardPresent()) {
    return;
  }

  if (!rfid.PICC_ReadCardSerial()) {
    return;
  }

  if (rfid.uid.uidByte[0] == 0xDE) {
    analogWrite(redPin, 0);
    analogWrite(greenPin, 255);
    Serial.println("Card accepted");
  } else {
    analogWrite(redPin, 255);
    analogWrite(greenPin, 0);
    Serial.println("Card rejected");
  }

  delay(1200);
}
