#include <Preferences.h>
Preferences prefs; const int ledPin=2; void setup(){Serial.begin(115200); ledcSetup(0,5000,8); ledcAttachPin(ledPin,0); prefs.begin("pwm", true); int v=prefs.getInt("level",0); ledcWrite(0,v); Serial.println(v);} void loop(){}
