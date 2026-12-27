#include <WiFi.h>
#include <esp_now.h>
uint8_t peerAddress[] = {0x24,0x6F,0x28,0x00,0x00,0x00}; int ackValue=1; void onRecv(const uint8_t *mac, const uint8_t *data, int len){esp_now_send(peerAddress,(uint8_t*)&ackValue,sizeof(ackValue));} void setup(){WiFi.mode(WIFI_STA); esp_now_init(); esp_now_peer_info_t peerInfo={}; memcpy(peerInfo.peer_addr, peerAddress, 6); esp_now_add_peer(&peerInfo); esp_now_register_recv_cb(onRecv);} void loop(){}
