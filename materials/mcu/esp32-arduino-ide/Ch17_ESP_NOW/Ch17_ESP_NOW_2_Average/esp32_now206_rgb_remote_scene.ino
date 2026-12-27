#include <WiFi.h>
#include <esp_now.h>
int sceneValue=0; void onRecv(const uint8_t *mac, const uint8_t *data, int len){memcpy(&sceneValue,data,sizeof(sceneValue)); digitalWrite(2,sceneValue==0); digitalWrite(4,sceneValue==1); digitalWrite(5,sceneValue==2);} void setup(){pinMode(2,OUTPUT); pinMode(4,OUTPUT); pinMode(5,OUTPUT); WiFi.mode(WIFI_STA); esp_now_init(); esp_now_register_recv_cb(onRecv);} void loop(){}
