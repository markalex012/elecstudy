#include <Preferences.h>
Preferences prefs; const int ledPin=2; int pwmValue=120; void setup(){ledcSetup(0,5000,8); ledcAttachPin(ledPin,0); prefs.begin("pwm", false); pwmValue=prefs.getInt("level",120); ledcWrite(0,pwmValue);} void loop(){if(Serial.available()){pwmValue=constrain(Serial.parseInt(),0,255); ledcWrite(0,pwmValue); prefs.putInt("level",pwmValue);}}
