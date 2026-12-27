#include <Preferences.h>
Preferences prefs; void setup(){prefs.begin("demo", false); prefs.putString("name", "ESP32"); prefs.end();} void loop(){}
