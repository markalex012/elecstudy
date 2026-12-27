#include <BluetoothSerial.h>
BluetoothSerial SerialBT; int modeValue=0; const int ledPin=2; void setup(){ledcSetup(0,5000,8); ledcAttachPin(ledPin,0); SerialBT.begin("ESP32_BT");} void loop(){if(SerialBT.available()){String cmd=SerialBT.readStringUntil('
'); cmd.trim(); if(cmd=="MODE0") modeValue=0; if(cmd=="MODE1") modeValue=1; if(cmd=="MODE2") modeValue=2;} if(modeValue==0) ledcWrite(0,0); if(modeValue==1) ledcWrite(0,100); if(modeValue==2) ledcWrite(0,255); delay(80);}
