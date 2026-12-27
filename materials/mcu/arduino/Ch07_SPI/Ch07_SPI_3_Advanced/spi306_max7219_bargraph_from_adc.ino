#include <SPI.h>

const int csMax = 10;
const int sensorPin = A0;
byte bars[9] = {0x00, 0x01, 0x03, 0x07, 0x0F, 0x1F, 0x3F, 0x7F, 0xFF};

void sendMax(byte reg, byte data) {
  digitalWrite(csMax, LOW);
  SPI.transfer(reg);
  SPI.transfer(data);
  digitalWrite(csMax, HIGH);
}

void setup() {
  pinMode(csMax, OUTPUT);
  SPI.begin();
  Serial.begin(9600);
  sendMax(0x0C, 0x01);
  sendMax(0x09, 0x00);
  sendMax(0x0A, 0x08);
  sendMax(0x0B, 0x00);
}

void loop() {
  int value = analogRead(sensorPin);
  int level = map(value, 0, 1023, 0, 8);
  sendMax(0x01, bars[level]);

  Serial.print("ADC=");
  Serial.print(value);
  Serial.print(" Level=");
  Serial.println(level);
  delay(200);
}
