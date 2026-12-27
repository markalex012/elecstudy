#include <WiFi.h>
void setup(){Serial.begin(115200); WiFi.begin("YOUR_WIFI","YOUR_PASSWORD"); while(WiFi.status()!=WL_CONNECTED) delay(300);} void loop(){if(Serial.available()){String cmd=Serial.readStringUntil('\n'); cmd.trim(); if(cmd=="ip") Serial.println(WiFi.localIP()); if(cmd=="rssi") Serial.println(WiFi.RSSI());}}
