#include <WiFi.h>
#include <esp_now.h>
uint8_t peerAddress[] = {0x24,0x6F,0x28,0x00,0x00,0x00}; const int sensorPin=34; void setup(){analogSetPinAttenuation(sensorPin, ADC_11db); WiFi.mode(WIFI_STA); esp_now_init(); esp_now_peer_info_t peerInfo={}; memcpy(peerInfo.peer_addr, peerAddress, 6); esp_now_add_peer(&peerInfo);} void loop(){int value=analogRead(sensorPin); esp_now_send(peerAddress,(uint8_t*)&value,sizeof(value)); delay(500);}
