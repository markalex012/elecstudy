#include <Preferences.h>
Preferences prefs; int thresholdValue=40; void setup(){Serial.begin(115200); prefs.begin("touch", false); thresholdValue=prefs.getInt("thr",40);} void loop(){if(Serial.available()){thresholdValue=Serial.parseInt(); prefs.putInt("thr",thresholdValue); Serial.println(thresholdValue);}}
