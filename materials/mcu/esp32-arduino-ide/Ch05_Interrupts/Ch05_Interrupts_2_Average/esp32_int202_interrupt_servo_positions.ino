#include <ESP32Servo.h>
Servo myServo; const int buttonPin=13; volatile bool nextPos=false; int positions[]={0,45,90,135,180}; int indexValue=0;
void IRAM_ATTR onPress(){ nextPos=true; }
void setup(){ pinMode(buttonPin,INPUT_PULLUP); myServo.attach(26); attachInterrupt(digitalPinToInterrupt(buttonPin), onPress, FALLING); }
void loop(){ if(nextPos){ nextPos=false; indexValue=(indexValue+1)%5; myServo.write(positions[indexValue]); delay(180);} }
