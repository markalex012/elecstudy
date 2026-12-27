#include <WiFi.h>
#include <esp_now.h>
char textValue[32]; void onRecv(const uint8_t *mac, const uint8_t *data, int len){memcpy(textValue, data, len); textValue[len]=0; Serial.println(textValue);} void setup(){Serial.begin(115200); WiFi.mode(WIFI_STA); esp_now_init(); esp_now_register_recv_cb(onRecv);} void loop(){}
