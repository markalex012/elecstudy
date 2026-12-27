#include <BluetoothSerial.h>
BluetoothSerial SerialBT; int modeValue=0; void setup(){SerialBT.begin("ESP32_BT");} void loop(){if(SerialBT.available()){modeValue=(modeValue+1)%4;} SerialBT.println(modeValue); delay(1200);}
