#include <BluetoothSerial.h>
#include <ESP32Servo.h>
BluetoothSerial SerialBT; Servo myServo; void setup(){myServo.attach(13); SerialBT.begin("ESP32_BT");} void loop(){if(SerialBT.available()){int a=constrain(SerialBT.parseInt(),0,180); myServo.write(a); SerialBT.println(a);}}
