#include <WiFi.h>
void setup(){Serial.begin(115200); WiFi.begin("YOUR_WIFI","YOUR_PASSWORD"); while(WiFi.status()!=WL_CONNECTED) delay(300);} void loop(){Serial.print("Connected time ms "); Serial.println(millis()); delay(1500);}
