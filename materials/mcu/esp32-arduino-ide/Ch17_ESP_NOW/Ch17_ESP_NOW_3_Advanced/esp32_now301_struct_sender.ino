#include <WiFi.h>
#include <esp_now.h>
typedef struct { int mode; int value; } Message; uint8_t peerAddress[] = {0x24,0x6F,0x28,0x00,0x00,0x00}; Message msg={0,100}; void setup(){WiFi.mode(WIFI_STA); esp_now_init(); esp_now_peer_info_t peerInfo={}; memcpy(peerInfo.peer_addr, peerAddress, 6); esp_now_add_peer(&peerInfo);} void loop(){esp_now_send(peerAddress,(uint8_t*)&msg,sizeof(msg)); msg.mode=(msg.mode+1)%3; msg.value+=10; delay(900);}
