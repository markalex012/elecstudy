#include <WiFi.h>
#include <esp_now.h>
char lineText[32]; void onRecv(const uint8_t *mac, const uint8_t *data, int len){memcpy(lineText,data,len); lineText[len]=0; Serial.println(lineText);} void setup(){Serial.begin(115200); WiFi.mode(WIFI_STA); esp_now_init(); esp_now_register_recv_cb(onRecv);} void loop(){}
