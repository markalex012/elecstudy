#include <WiFi.h>
#include <esp_now.h>
typedef struct { int adc; int touch; } Packet; Packet packet; uint8_t peerAddress[] = {0x24,0x6F,0x28,0x00,0x00,0x00}; void setup(){analogSetPinAttenuation(34, ADC_11db); WiFi.mode(WIFI_STA); esp_now_init(); esp_now_peer_info_t peerInfo={}; memcpy(peerInfo.peer_addr, peerAddress, 6); esp_now_add_peer(&peerInfo);} void loop(){packet.adc=analogRead(34); packet.touch=touchRead(T0); esp_now_send(peerAddress,(uint8_t*)&packet,sizeof(packet)); delay(700);}
