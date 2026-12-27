#include <BluetoothSerial.h>
BluetoothSerial SerialBT; void setup(){SerialBT.begin("ESP32_BT");} void loop(){SerialBT.println("BT ready"); delay(1500);}
