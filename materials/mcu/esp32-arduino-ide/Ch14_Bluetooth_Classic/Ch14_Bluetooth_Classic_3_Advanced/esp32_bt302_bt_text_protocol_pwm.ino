#include <BluetoothSerial.h>
BluetoothSerial SerialBT; const int ledPin=2; void setup(){ledcSetup(0,5000,8); ledcAttachPin(ledPin,0); SerialBT.begin("ESP32_BT");} void loop(){if(SerialBT.available()){String cmd=SerialBT.readStringUntil('
'); cmd.trim(); if(cmd.startsWith("PWM:")){int v=constrain(cmd.substring(4).toInt(),0,255); ledcWrite(0,v);}}}
