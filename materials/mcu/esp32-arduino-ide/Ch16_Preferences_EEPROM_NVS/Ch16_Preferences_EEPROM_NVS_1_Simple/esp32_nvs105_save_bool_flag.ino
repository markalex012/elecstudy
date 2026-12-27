#include <Preferences.h>
Preferences prefs; void setup(){prefs.begin("demo", false); prefs.putBool("flag", true); prefs.end();} void loop(){}
