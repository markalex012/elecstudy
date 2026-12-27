#include <BluetoothSerial.h>
BluetoothSerial SerialBT; void setup(){Serial.begin(115200); SerialBT.begin("ESP32_BT");} void loop(){SerialBT.println("Hello Bluetooth"); delay(1000);}
