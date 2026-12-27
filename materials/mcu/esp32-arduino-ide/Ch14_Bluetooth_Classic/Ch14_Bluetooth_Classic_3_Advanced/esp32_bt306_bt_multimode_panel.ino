#include <BluetoothSerial.h>
BluetoothSerial SerialBT; int modeValue=0; void setup(){SerialBT.begin("ESP32_BT");} void loop(){if(SerialBT.available()){char c=SerialBT.read(); if(c=='a') modeValue=0; if(c=='b') modeValue=1; if(c=='c') modeValue=2;} SerialBT.println(modeValue); delay(500);}
