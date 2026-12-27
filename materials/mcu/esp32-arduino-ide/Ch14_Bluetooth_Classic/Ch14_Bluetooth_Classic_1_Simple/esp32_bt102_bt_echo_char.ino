#include <BluetoothSerial.h>
BluetoothSerial SerialBT; void setup(){Serial.begin(115200); SerialBT.begin("ESP32_BT");} void loop(){if(SerialBT.available()){char c=SerialBT.read(); SerialBT.print("Echo: "); SerialBT.println(c);}}
