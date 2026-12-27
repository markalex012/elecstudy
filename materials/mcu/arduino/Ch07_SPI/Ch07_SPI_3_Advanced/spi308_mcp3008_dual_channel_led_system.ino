#include <SPI.h>

const int csAdc = 10;
const int led1 = 8;
const int led2 = 9;

int readMCP3008(int channel) {
  digitalWrite(csAdc, LOW);
  SPI.transfer(0x01);
  int highByte = SPI.transfer((0x08 | channel) << 4);
  int lowByte = SPI.transfer(0x00);
  digitalWrite(csAdc, HIGH);
  return ((highByte & 0x03) << 8) | lowByte;
}

void setup() {
  pinMode(csAdc, OUTPUT);
  digitalWrite(csAdc, HIGH);
  pinMode(led1, OUTPUT);
  pinMode(led2, OUTPUT);
  SPI.begin();
  Serial.begin(9600);
}

void loop() {
  int ch0 = readMCP3008(0);
  int ch1 = readMCP3008(1);

  digitalWrite(led1, ch0 > 512);
  digitalWrite(led2, ch1 > 512);

  Serial.print("CH0=");
  Serial.print(ch0);
  Serial.print(" CH1=");
  Serial.println(ch1);
  delay(200);
}
