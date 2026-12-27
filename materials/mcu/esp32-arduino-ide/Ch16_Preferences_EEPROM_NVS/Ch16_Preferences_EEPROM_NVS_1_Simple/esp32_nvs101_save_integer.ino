#include <Preferences.h>
Preferences prefs; void setup(){Serial.begin(115200); prefs.begin("demo", false); prefs.putInt("value", 42); Serial.println("Saved"); prefs.end();} void loop(){}
