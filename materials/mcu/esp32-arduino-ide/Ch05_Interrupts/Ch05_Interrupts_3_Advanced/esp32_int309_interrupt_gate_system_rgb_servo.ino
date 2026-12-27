#include <ESP32Servo.h>
Servo myServo; const int sensorPin=13, redPin=2, greenPin=4; volatile bool openGate=false;
void IRAM_ATTR onTrigger(){ openGate=!openGate; }
void setup(){ pinMode(sensorPin,INPUT_PULLUP); myServo.attach(26); pinMode(redPin,OUTPUT); pinMode(greenPin,OUTPUT); attachInterrupt(digitalPinToInterrupt(sensorPin), onTrigger, FALLING); }
void loop(){ if(openGate){ myServo.write(180); digitalWrite(redPin,LOW); digitalWrite(greenPin,HIGH); } else { myServo.write(0); digitalWrite(redPin,HIGH); digitalWrite(greenPin,LOW); } delay(50); }
