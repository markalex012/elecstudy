#include <WiFi.h>
#include <esp_now.h>
void setup(){Serial.begin(115200); WiFi.mode(WIFI_STA); if(esp_now_init()==ESP_OK) Serial.println("ESP-NOW ready");} void loop(){}
