#include <BluetoothSerial.h>
BluetoothSerial SerialBT; void setup(){SerialBT.begin("ESP32_BT");} void loop(){if(SerialBT.available()){char c=SerialBT.read(); if(c=='a') SerialBT.println("Mode A"); if(c=='b') SerialBT.println("Mode B"); if(c=='c') SerialBT.println("Mode C");}}
