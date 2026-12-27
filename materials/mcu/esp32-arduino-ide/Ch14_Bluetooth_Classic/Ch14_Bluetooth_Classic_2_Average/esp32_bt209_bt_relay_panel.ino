#include <BluetoothSerial.h>
BluetoothSerial SerialBT; const int relayPin=27; void setup(){pinMode(relayPin,OUTPUT); SerialBT.begin("ESP32_BT");} void loop(){if(SerialBT.available()){char c=SerialBT.read(); if(c=='1') digitalWrite(relayPin,HIGH); if(c=='0') digitalWrite(relayPin,LOW);}}
