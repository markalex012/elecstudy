#include <WiFi.h>
void setup(){Serial.begin(115200); WiFi.mode(WIFI_STA); WiFi.disconnect();} void loop(){int n=WiFi.scanNetworks(); for(int i=0;i<n;i++){Serial.print(WiFi.SSID(i)); Serial.print(" "); Serial.println(WiFi.RSSI(i));} delay(5000);}
