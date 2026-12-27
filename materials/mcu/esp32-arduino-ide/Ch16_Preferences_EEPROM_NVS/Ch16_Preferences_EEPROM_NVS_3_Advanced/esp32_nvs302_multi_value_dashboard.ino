#include <Preferences.h>
Preferences prefs; void setup(){Serial.begin(115200); prefs.begin("dash", false); prefs.putInt("mode",2); prefs.putInt("bright",180); prefs.putBool("alarm",true);} void loop(){}
