#include <BluetoothSerial.h>
#include <ESP32Servo.h>
BluetoothSerial SerialBT; Servo myServo; const int r=2,g=4,b=5; void setup(){myServo.attach(13); pinMode(r,OUTPUT); pinMode(g,OUTPUT); pinMode(b,OUTPUT); SerialBT.begin("ESP32_BT");} void loop(){if(SerialBT.available()){char c=SerialBT.read(); if(c=='r'){digitalWrite(r,1); myServo.write(0);} if(c=='g'){digitalWrite(g,1); myServo.write(90);} if(c=='b'){digitalWrite(b,1); myServo.write(180);}}}
