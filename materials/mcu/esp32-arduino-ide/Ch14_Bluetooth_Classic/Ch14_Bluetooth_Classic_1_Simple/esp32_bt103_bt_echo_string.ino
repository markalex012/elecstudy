#include <BluetoothSerial.h>
BluetoothSerial SerialBT; String lineText=""; void setup(){SerialBT.begin("ESP32_BT");} void loop(){while(SerialBT.available()){char c=SerialBT.read(); if(c=='
'){SerialBT.println(lineText); lineText="";} else if(c!=''){lineText+=c;}}}
