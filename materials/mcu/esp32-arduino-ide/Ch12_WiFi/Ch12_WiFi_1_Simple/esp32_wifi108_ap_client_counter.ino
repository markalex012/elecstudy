#include <WiFi.h>
void setup(){Serial.begin(115200); WiFi.softAP("ESP32_AP","12345678");} void loop(){Serial.print("Clients "); Serial.println(WiFi.softAPgetStationNum()); delay(1500);}
