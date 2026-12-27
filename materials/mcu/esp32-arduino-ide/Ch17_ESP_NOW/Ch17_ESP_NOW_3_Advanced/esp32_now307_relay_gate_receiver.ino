#include <WiFi.h>
#include <esp_now.h>
bool gateOpen=false; void onRecv(const uint8_t *mac, const uint8_t *data, int len){memcpy(&gateOpen,data,sizeof(gateOpen)); digitalWrite(27,gateOpen);} void setup(){pinMode(27,OUTPUT); WiFi.mode(WIFI_STA); esp_now_init(); esp_now_register_recv_cb(onRecv);} void loop(){}
