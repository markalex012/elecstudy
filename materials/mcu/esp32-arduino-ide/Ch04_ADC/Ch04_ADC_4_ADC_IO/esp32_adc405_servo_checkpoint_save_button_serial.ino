#include <ESP32Servo.h>
Servo myServo; const int sensorPin=34, saveButton=13; int savedAngle=90;
void setup(){ Serial.begin(115200); analogSetPinAttenuation(sensorPin, ADC_11db); pinMode(saveButton,INPUT_PULLUP); myServo.attach(26); }
void loop(){ int angle=map(analogRead(sensorPin),0,4095,0,180); myServo.write(angle); if(digitalRead(saveButton)==LOW){ savedAngle=angle; delay(220); } if(Serial.available() && Serial.read()=='p'){ myServo.write(savedAngle); delay(600); } }
