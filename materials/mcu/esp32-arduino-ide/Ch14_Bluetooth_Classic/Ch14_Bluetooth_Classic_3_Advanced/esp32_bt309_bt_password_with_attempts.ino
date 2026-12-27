#include <BluetoothSerial.h>
BluetoothSerial SerialBT; const String passwordText="2468"; int attempts=3; void setup(){SerialBT.begin("ESP32_BT");} void loop(){if(SerialBT.available() && attempts>0){String line=SerialBT.readStringUntil('
'); line.trim(); if(line==passwordText){SerialBT.println("OPEN"); attempts=3;} else {attempts--; SerialBT.println(attempts);}}}
