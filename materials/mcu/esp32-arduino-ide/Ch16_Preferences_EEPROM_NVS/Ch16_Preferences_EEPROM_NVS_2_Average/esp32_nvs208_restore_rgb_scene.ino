#include <Preferences.h>
Preferences prefs; void setup(){Serial.begin(115200); prefs.begin("rgb", true); Serial.println(prefs.getInt("scene",0)); prefs.end();} void loop(){}
