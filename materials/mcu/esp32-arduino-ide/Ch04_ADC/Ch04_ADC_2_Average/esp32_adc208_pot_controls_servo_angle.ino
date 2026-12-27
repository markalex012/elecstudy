#include <ESP32Servo.h>
Servo myServo; const int sensorPin = 34;
void setup(){ analogSetPinAttenuation(sensorPin, ADC_11db); myServo.attach(13); }
void loop(){ myServo.write(map(analogRead(sensorPin), 0, 4095, 0, 180)); delay(20); }
