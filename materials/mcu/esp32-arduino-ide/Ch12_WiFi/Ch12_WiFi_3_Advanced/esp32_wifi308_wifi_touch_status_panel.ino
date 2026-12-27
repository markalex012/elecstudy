#include <WiFi.h>
void setup(){Serial.begin(115200); WiFi.begin("YOUR_WIFI","YOUR_PASSWORD");} void loop(){if(touchRead(T0)<40) Serial.println(WiFi.localIP()); delay(150);}
