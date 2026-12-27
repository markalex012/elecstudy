#include <ESP32Servo.h>
Servo myServo; const int stopPin=13; volatile bool lockServo=false; int angleValue=0; int directionValue=4;
void IRAM_ATTR onStop(){ lockServo=!lockServo; }
void setup(){ pinMode(stopPin,INPUT_PULLUP); myServo.attach(26); attachInterrupt(digitalPinToInterrupt(stopPin), onStop, FALLING); }
void loop(){ if(!lockServo){ myServo.write(angleValue); angleValue+=directionValue; if(angleValue<=0||angleValue>=180) directionValue=-directionValue; delay(60);} }
