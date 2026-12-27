#include <WiFi.h>
#include <esp_now.h>
uint8_t peerAddress[] = {0x24,0x6F,0x28,0x00,0x00,0x00}; bool stateValue=false; void setup(){pinMode(2,OUTPUT); WiFi.mode(WIFI_STA); esp_now_init(); esp_now_peer_info_t peerInfo={}; memcpy(peerInfo.peer_addr, peerAddress, 6); esp_now_add_peer(&peerInfo);} void loop(){stateValue=!stateValue; digitalWrite(2,stateValue); esp_now_send(peerAddress, (uint8_t*)&stateValue, sizeof(stateValue)); delay(1000);}
