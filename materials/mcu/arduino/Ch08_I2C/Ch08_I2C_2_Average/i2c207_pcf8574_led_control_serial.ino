#include <Wire.h>

const byte pcfAddress = 0x20;
char command;
byte outputValue = 0x00;

void setup() {
  Serial.begin(9600);
  Wire.begin();
  Serial.println("PCF8574 LED control: 1,2,3,4 toggle outputs");
}

void loop() {
  if (Serial.available() > 0) {
    command = Serial.read();

    if (command == '1') {
      outputValue ^= 0b00000001;
    }

    if (command == '2') {
      outputValue ^= 0b00000010;
    }

    if (command == '3') {
      outputValue ^= 0b00000100;
    }

    if (command == '4') {
      outputValue ^= 0b00001000;
    }

    Wire.beginTransmission(pcfAddress);
    Wire.write(outputValue);
    Wire.endTransmission();

    Serial.print("PCF output = ");
    Serial.println(outputValue, BIN);
  }
}
