#include <Preferences.h>
Preferences prefs; void setup(){Serial.begin(115200); prefs.begin("wifi", true); Serial.println(prefs.getString("ssid", "none")); prefs.end();} void loop(){}
