#include <WiFi.h>
#include <esp_now.h>
typedef struct { int mode; int value; } Message; Message msg; void onRecv(const uint8_t *mac, const uint8_t *data, int len){memcpy(&msg,data,sizeof(msg)); Serial.print(msg.mode); Serial.print(" "); Serial.println(msg.value);} void setup(){Serial.begin(115200); WiFi.mode(WIFI_STA); esp_now_init(); esp_now_register_recv_cb(onRecv);} void loop(){}
