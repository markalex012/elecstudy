#include <Preferences.h>
Preferences prefs; void setup(){Serial.begin(115200); prefs.begin("profile", false); prefs.putString("ssid", "HomeNet"); prefs.putString("pass", "12345678");} void loop(){}
