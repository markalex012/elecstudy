#include <Preferences.h>
Preferences prefs; int modeValue=0; void setup(){Serial.begin(115200); prefs.begin("station", false); modeValue=prefs.getInt("mode",0);} void loop(){if(Serial.available()){String cmd=Serial.readStringUntil('
'); cmd.trim(); if(cmd.startsWith("MODE:")){modeValue=cmd.substring(5).toInt(); prefs.putInt("mode",modeValue);} if(cmd=="SHOW") Serial.println(prefs.getInt("mode",0));}}
