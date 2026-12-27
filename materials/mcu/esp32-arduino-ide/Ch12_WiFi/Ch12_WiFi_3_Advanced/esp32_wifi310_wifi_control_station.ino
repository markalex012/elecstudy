#include <WiFi.h>
int modeValue=0; void setup(){Serial.begin(115200); WiFi.begin("YOUR_WIFI","YOUR_PASSWORD");} void loop(){if(Serial.available()) modeValue=Serial.parseInt(); if(modeValue==0) Serial.println(WiFi.localIP()); if(modeValue==1) Serial.println(WiFi.RSSI()); if(modeValue==2) Serial.println(WiFi.status()); delay(1200);}
