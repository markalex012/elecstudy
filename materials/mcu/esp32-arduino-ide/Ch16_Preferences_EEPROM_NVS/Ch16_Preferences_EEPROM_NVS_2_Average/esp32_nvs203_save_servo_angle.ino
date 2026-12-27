#include <Preferences.h>
#include <ESP32Servo.h>
Preferences prefs; Servo myServo; void setup(){myServo.attach(13); prefs.begin("servo", false); int a=prefs.getInt("angle",90); myServo.write(a);} void loop(){if(Serial.available()){int a=constrain(Serial.parseInt(),0,180); myServo.write(a); prefs.putInt("angle",a);}}
