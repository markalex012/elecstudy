#include <BluetoothSerial.h>
BluetoothSerial SerialBT; void setup(){Serial.begin(115200); SerialBT.begin("ESP32_BT");} void loop(){while(Serial.available()) SerialBT.write(Serial.read()); while(SerialBT.available()) Serial.write(SerialBT.read());}
