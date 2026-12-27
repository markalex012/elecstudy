#include <WiFi.h>
const char* ssid="YOUR_WIFI"; const char* password="YOUR_PASSWORD"; void setup(){Serial.begin(115200); WiFi.begin(ssid,password); while(WiFi.status()!=WL_CONNECTED) delay(300);} void loop(){Serial.print("SSID "); Serial.println(WiFi.SSID()); Serial.print("IP "); Serial.println(WiFi.localIP()); Serial.print("RSSI "); Serial.println(WiFi.RSSI()); delay(2500);}
