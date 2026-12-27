#include <WiFi.h>
void setup(){Serial.begin(115200); WiFi.mode(WIFI_STA); WiFi.disconnect(); delay(100); int n=WiFi.scanNetworks(); for(int i=0;i<n;i++){Serial.println(WiFi.SSID(i));}} void loop(){}
