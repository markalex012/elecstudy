#include <WiFi.h>
#include <esp_now.h>
uint8_t peerAddress[] = {0x24,0x6F,0x28,0x00,0x00,0x00}; const int buttonPin=13; bool armed=true; bool stateValue=true; void setup(){pinMode(buttonPin,INPUT_PULLUP); WiFi.mode(WIFI_STA); esp_now_init(); esp_now_peer_info_t peerInfo={}; memcpy(peerInfo.peer_addr, peerAddress, 6); esp_now_add_peer(&peerInfo);} void loop(){if(digitalRead(buttonPin)==LOW && armed){esp_now_send(peerAddress,(uint8_t*)&stateValue,sizeof(stateValue)); armed=false;} if(digitalRead(buttonPin)==HIGH) armed=true; delay(30);}
