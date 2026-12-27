#include <Preferences.h>
Preferences prefs; unsigned long counterValue=0; void setup(){Serial.begin(115200); prefs.begin("resume", false); counterValue=prefs.getULong("cnt",0);} void loop(){counterValue++; prefs.putULong("cnt",counterValue); Serial.println(counterValue); delay(1000);}
