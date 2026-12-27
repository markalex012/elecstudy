#include <WiFi.h>
#include <ESP32Servo.h>
Servo myServo; void setup(){myServo.attach(13); WiFi.begin("YOUR_WIFI","YOUR_PASSWORD");} void loop(){if(WiFi.status()==WL_CONNECTED) myServo.write(180); else myServo.write(0); delay(400);}
