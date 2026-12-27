#include <BluetoothSerial.h>
#include <ESP32Servo.h>
BluetoothSerial SerialBT; Servo myServo; void setup(){myServo.attach(13); SerialBT.begin("ESP32_BT");} void loop(){if(SerialBT.available()){char c=SerialBT.read(); if(c=='o') myServo.write(180); if(c=='c') myServo.write(0);}}
