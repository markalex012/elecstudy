#include <SPI.h>

const int ssPin = 10;

void setup() {
  Serial.begin(9600);
  pinMode(ssPin, OUTPUT);
  digitalWrite(ssPin, HIGH);
  SPI.begin();
  Serial.println("SPI transfer with SS control");
}

void loop() {
  digitalWrite(ssPin, LOW);
  SPI.transfer(0xA5);
  digitalWrite(ssPin, HIGH);

  Serial.println("SS LOW -> sent 0xA5 -> SS HIGH");
  delay(1000);
}
