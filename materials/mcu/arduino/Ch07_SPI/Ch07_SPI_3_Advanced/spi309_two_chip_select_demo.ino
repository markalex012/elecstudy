#include <SPI.h>

const int cs1 = 10;
const int cs2 = 9;

void setup() {
  pinMode(cs1, OUTPUT);
  pinMode(cs2, OUTPUT);
  digitalWrite(cs1, HIGH);
  digitalWrite(cs2, HIGH);
  SPI.begin();
  Serial.begin(9600);
  Serial.println("Two chip select SPI demo");
}

void loop() {
  digitalWrite(cs1, LOW);
  SPI.transfer(0x11);
  digitalWrite(cs1, HIGH);
  Serial.println("Sent 0x11 to device 1");
  delay(500);

  digitalWrite(cs2, LOW);
  SPI.transfer(0x22);
  digitalWrite(cs2, HIGH);
  Serial.println("Sent 0x22 to device 2");
  delay(500);
}
