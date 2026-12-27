#include <WiFi.h>
void setup(){Serial.begin(115200); WiFi.mode(WIFI_AP_STA); WiFi.softAP("ESP32_AP","12345678"); WiFi.begin("YOUR_WIFI","YOUR_PASSWORD");} void loop(){Serial.print("AP "); Serial.print(WiFi.softAPIP()); Serial.print(" STA "); Serial.println(WiFi.localIP()); delay(2000);}
