#include <Preferences.h>
Preferences prefs; int modeValue=0; void setup(){Serial.begin(115200); prefs.begin("mode", false); modeValue=prefs.getInt("last",0);} void loop(){modeValue=(modeValue+1)%4; prefs.putInt("last",modeValue); Serial.println(modeValue); delay(1200);}
