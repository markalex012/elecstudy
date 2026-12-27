#include <BluetoothSerial.h>
BluetoothSerial SerialBT; int counterValue=0; void setup(){SerialBT.begin("ESP32_BT");} void loop(){SerialBT.println(counterValue++); delay(700);}
