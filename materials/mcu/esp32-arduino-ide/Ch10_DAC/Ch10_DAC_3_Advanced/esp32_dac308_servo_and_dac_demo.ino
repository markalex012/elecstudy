#include <ESP32Servo.h>
Servo myServo; int value=0;
void setup(){ myServo.attach(13); }
void loop(){ dacWrite(25,value); myServo.write(map(value,0,255,0,180)); value=(value+4)%256; delay(40); }
