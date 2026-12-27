#include <Preferences.h>
Preferences prefs; void setup(){Serial.begin(115200); prefs.begin("wifi", false); prefs.putString("ssid", "ClassWiFi"); prefs.end();} void loop(){}
