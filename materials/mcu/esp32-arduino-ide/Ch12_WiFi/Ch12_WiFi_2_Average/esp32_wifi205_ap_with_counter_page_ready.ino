#include <WiFi.h>
int counterValue=0; void setup(){Serial.begin(115200); WiFi.softAP("ESP32_Class_AP","12345678");} void loop(){Serial.print("AP IP "); Serial.print(WiFi.softAPIP()); Serial.print(" Counter "); Serial.println(counterValue++); delay(1000);}
