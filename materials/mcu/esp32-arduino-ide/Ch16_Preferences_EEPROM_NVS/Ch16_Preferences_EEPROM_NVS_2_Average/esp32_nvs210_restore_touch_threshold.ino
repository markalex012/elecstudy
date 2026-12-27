#include <Preferences.h>
Preferences prefs; void setup(){Serial.begin(115200); prefs.begin("touch", true); Serial.println(prefs.getInt("thr",40)); prefs.end();} void loop(){}
