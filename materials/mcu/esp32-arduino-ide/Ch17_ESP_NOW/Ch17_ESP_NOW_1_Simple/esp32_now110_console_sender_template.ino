#include <WiFi.h>
#include <esp_now.h>
uint8_t peerAddress[] = {0x24,0x6F,0x28,0x00,0x00,0x00}; void setup(){Serial.begin(115200); WiFi.mode(WIFI_STA); esp_now_init(); esp_now_peer_info_t peerInfo={}; memcpy(peerInfo.peer_addr, peerAddress, 6); esp_now_add_peer(&peerInfo);} void loop(){if(Serial.available()){int value=Serial.parseInt(); esp_now_send(peerAddress, (uint8_t*)&value, sizeof(value));}}
