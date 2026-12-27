#include <BluetoothSerial.h>
BluetoothSerial SerialBT; const int ledPin=2; void setup(){pinMode(ledPin,OUTPUT); SerialBT.begin("ESP32_BT");} void loop(){if(SerialBT.available()){String cmd=SerialBT.readStringUntil('
'); cmd.trim(); if(cmd=="LED:ON") digitalWrite(ledPin,HIGH); if(cmd=="LED:OFF") digitalWrite(ledPin,LOW);}}
