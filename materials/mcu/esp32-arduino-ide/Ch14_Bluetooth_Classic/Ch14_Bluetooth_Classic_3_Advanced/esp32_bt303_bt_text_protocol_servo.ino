#include <BluetoothSerial.h>
#include <ESP32Servo.h>
BluetoothSerial SerialBT; Servo myServo; void setup(){myServo.attach(13); SerialBT.begin("ESP32_BT");} void loop(){if(SerialBT.available()){String cmd=SerialBT.readStringUntil('
'); cmd.trim(); if(cmd.startsWith("SERVO:")) myServo.write(constrain(cmd.substring(6).toInt(),0,180));}}
