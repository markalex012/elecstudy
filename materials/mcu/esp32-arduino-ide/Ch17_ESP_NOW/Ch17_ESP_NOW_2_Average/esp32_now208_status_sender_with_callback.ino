#include <WiFi.h>
#include <esp_now.h>
uint8_t peerAddress[] = {0x24,0x6F,0x28,0x00,0x00,0x00}; int counterValue=0; void onSent(const uint8_t *mac, esp_now_send_status_t status){Serial.println(status==ESP_NOW_SEND_SUCCESS ? "OK":"FAIL");} void setup(){Serial.begin(115200); WiFi.mode(WIFI_STA); esp_now_init(); esp_now_register_send_cb(onSent); esp_now_peer_info_t peerInfo={}; memcpy(peerInfo.peer_addr, peerAddress, 6); esp_now_add_peer(&peerInfo);} void loop(){esp_now_send(peerAddress,(uint8_t*)&counterValue,sizeof(counterValue)); counterValue++; delay(800);}
