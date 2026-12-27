#include <Preferences.h>
Preferences prefs; void setup(){Serial.begin(115200); prefs.begin("demo", false);} void loop(){if(Serial.available()){int v=Serial.parseInt(); prefs.putInt("serial",v); Serial.println(v);}}
