#include <BluetoothSerial.h>
BluetoothSerial SerialBT; unsigned long counterValue=0; void setup(){SerialBT.begin("ESP32_BT");} void loop(){SerialBT.print("Counter "); SerialBT.println(counterValue++); delay(800);}
