#include <Preferences.h>
#include <ESP32Servo.h>
Preferences prefs; Servo myServo; void setup(){Serial.begin(115200); myServo.attach(13); prefs.begin("servo", true); int a=prefs.getInt("angle",90); myServo.write(a); Serial.println(a);} void loop(){}
