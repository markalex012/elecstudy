#include <BluetoothSerial.h>
BluetoothSerial SerialBT; const int ledPin=2; void setup(){pinMode(ledPin,OUTPUT); SerialBT.begin("ESP32_BT");} void loop(){if(SerialBT.available()){char c=SerialBT.read(); if(c=='1') digitalWrite(ledPin,HIGH); if(c=='0') digitalWrite(ledPin,LOW);}}
