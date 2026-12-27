#include <SPI.h>
#include <MFRC522.h>

const int ssPin = 10;
const int rstPin = 9;
const int ledPin = 8;
MFRC522 rfid(ssPin, rstPin);

void setup() {
  pinMode(ledPin, OUTPUT);
  Serial.begin(9600);
  SPI.begin();
  rfid.PCD_Init();
  Serial.println("RC522 simple access example");
}

void loop() {
  if (!rfid.PICC_IsNewCardPresent()) {
    return;
  }

  if (!rfid.PICC_ReadCardSerial()) {
    return;
  }

  if (rfid.uid.uidByte[0] == 0xDE) {
    digitalWrite(ledPin, HIGH);
    Serial.println("Access granted");
  } else {
    digitalWrite(ledPin, LOW);
    Serial.println("Access denied");
  }

  delay(1000);
}
