#include <BluetoothSerial.h>
BluetoothSerial SerialBT; const int in1=18,in2=19,enA=23; void setup(){pinMode(in1,OUTPUT); pinMode(in2,OUTPUT); digitalWrite(in1,HIGH); digitalWrite(in2,LOW); ledcSetup(0,1000,8); ledcAttachPin(enA,0); SerialBT.begin("ESP32_BT");} void loop(){if(SerialBT.available()){int s=constrain(SerialBT.parseInt(),0,255); ledcWrite(0,s); SerialBT.println(s);}}
