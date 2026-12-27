#include <WiFi.h>
const bool useAP=true; void setup(){Serial.begin(115200); if(useAP){WiFi.softAP("ESP32_AP","12345678"); Serial.println(WiFi.softAPIP());} else {WiFi.begin("YOUR_WIFI","YOUR_PASSWORD");}} void loop(){}
