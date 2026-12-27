#include <Preferences.h>
Preferences prefs; void setup(){Serial.begin(115200); prefs.begin("demo", true); Serial.println(prefs.getBool("flag", false)); prefs.end();} void loop(){}
