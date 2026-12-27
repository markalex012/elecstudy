#include <BluetoothSerial.h>
BluetoothSerial SerialBT; const int r=2,g=4,b=5; void setup(){pinMode(r,OUTPUT); pinMode(g,OUTPUT); pinMode(b,OUTPUT); SerialBT.begin("ESP32_BT");} void loop(){if(SerialBT.available()){char c=SerialBT.read(); digitalWrite(r,c=='r'); digitalWrite(g,c=='g'); digitalWrite(b,c=='b');}}
