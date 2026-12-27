#include <Preferences.h>
Preferences prefs; void setup(){Serial.begin(115200); prefs.begin("demo", true); Serial.println(prefs.getInt("value", 0)); prefs.end();} void loop(){}
