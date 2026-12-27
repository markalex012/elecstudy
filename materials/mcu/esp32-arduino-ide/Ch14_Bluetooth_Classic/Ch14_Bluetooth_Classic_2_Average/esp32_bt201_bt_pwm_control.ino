#include <BluetoothSerial.h>
BluetoothSerial SerialBT; const int ledPin=2; void setup(){ledcSetup(0,5000,8); ledcAttachPin(ledPin,0); SerialBT.begin("ESP32_BT");} void loop(){if(SerialBT.available()){int v=SerialBT.parseInt(); v=constrain(v,0,255); ledcWrite(0,v); SerialBT.println(v);}}
