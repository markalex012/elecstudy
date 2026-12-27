#include <Preferences.h>
Preferences prefs; void setup(){Serial.begin(115200); prefs.begin("dash", true); Serial.print(prefs.getInt("mode",0)); Serial.print(" "); Serial.print(prefs.getInt("bright",0)); Serial.print(" "); Serial.println(prefs.getBool("alarm",false));} void loop(){}
