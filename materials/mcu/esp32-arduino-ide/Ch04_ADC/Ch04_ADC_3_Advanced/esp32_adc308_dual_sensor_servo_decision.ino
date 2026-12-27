#include <ESP32Servo.h>
Servo myServo; const int sensorA=34, sensorB=35;
void setup(){ analogSetPinAttenuation(sensorA, ADC_11db); analogSetPinAttenuation(sensorB, ADC_11db); myServo.attach(13); }
void loop(){ int a=analogRead(sensorA), b=analogRead(sensorB); if(a>b+200) myServo.write(30); else if(b>a+200) myServo.write(150); else myServo.write(90); delay(80); }
