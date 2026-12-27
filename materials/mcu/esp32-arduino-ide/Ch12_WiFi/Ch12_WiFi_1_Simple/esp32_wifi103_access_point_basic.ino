#include <WiFi.h>
void setup(){Serial.begin(115200); WiFi.softAP("ESP32_Class_AP","12345678"); Serial.println(WiFi.softAPIP());} void loop(){}
