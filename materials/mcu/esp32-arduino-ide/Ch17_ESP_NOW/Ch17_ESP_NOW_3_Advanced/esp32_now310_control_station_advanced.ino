#include <WiFi.h>
#include <esp_now.h>
typedef struct { int mode; int level; } Packet; Packet packet; void onRecv(const uint8_t *mac, const uint8_t *data, int len){memcpy(&packet,data,sizeof(packet)); ledcWrite(0,packet.level);} void setup(){ledcSetup(0,5000,8); ledcAttachPin(2,0); WiFi.mode(WIFI_STA); esp_now_init(); esp_now_register_recv_cb(onRecv);} void loop(){}
