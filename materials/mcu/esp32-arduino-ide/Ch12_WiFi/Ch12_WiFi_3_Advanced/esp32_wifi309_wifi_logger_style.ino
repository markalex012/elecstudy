#include <WiFi.h>
unsigned long sampleId=0; void setup(){Serial.begin(115200); WiFi.begin("YOUR_WIFI","YOUR_PASSWORD");} void loop(){Serial.print("ID="); Serial.print(sampleId++); Serial.print(",STATUS="); Serial.println(WiFi.status()); delay(1000);}
