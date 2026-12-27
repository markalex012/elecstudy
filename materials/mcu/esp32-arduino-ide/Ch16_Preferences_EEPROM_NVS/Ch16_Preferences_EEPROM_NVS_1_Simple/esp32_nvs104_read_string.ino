#include <Preferences.h>
#include <Preferences.h>
Preferences prefs; void setup(){Serial.begin(115200); prefs.begin("demo", true); Serial.println(prefs.getString("name", "none")); prefs.end();} void loop(){}
