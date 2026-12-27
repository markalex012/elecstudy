#include <Preferences.h>
Preferences prefs; int sceneValue=0; void setup(){Serial.begin(115200); prefs.begin("rgb", false); sceneValue=prefs.getInt("scene",0);} void loop(){if(Serial.available()){sceneValue=Serial.parseInt(); prefs.putInt("scene",sceneValue); Serial.println(sceneValue);}}
