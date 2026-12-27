#include <BluetoothSerial.h>
BluetoothSerial SerialBT; void setup(){SerialBT.begin("ESP32_BT");} void loop(){if(touchRead(T0)<40) SerialBT.println("TOUCH"); delay(120);}
