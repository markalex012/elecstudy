#include <Preferences.h>
Preferences prefs; void setup(){prefs.begin("demo", false); prefs.clear(); prefs.end();} void loop(){}
