#include <ESP32Servo.h>
Servo myServo; const int sensorA=34, sensorB=35, in1=18, in2=19, enA=23;
void setup(){ analogSetPinAttenuation(sensorA, ADC_11db); analogSetPinAttenuation(sensorB, ADC_11db); myServo.attach(13); pinMode(in1,OUTPUT); pinMode(in2,OUTPUT); digitalWrite(in1,HIGH); digitalWrite(in2,LOW); ledcSetup(0,1000,8); ledcAttachPin(enA,0); }
void loop(){ myServo.write(map(analogRead(sensorA),0,4095,0,180)); ledcWrite(0,map(analogRead(sensorB),0,4095,0,255)); delay(15); }
