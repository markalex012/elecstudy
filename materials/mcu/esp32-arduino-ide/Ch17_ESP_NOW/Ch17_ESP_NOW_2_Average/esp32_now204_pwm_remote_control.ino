#include <WiFi.h>
#include <esp_now.h>
int pwmValue=0; void onRecv(const uint8_t *mac, const uint8_t *data, int len){memcpy(&pwmValue,data,sizeof(pwmValue)); pwmValue=constrain(pwmValue,0,255); ledcWrite(0,pwmValue);} void setup(){ledcSetup(0,5000,8); ledcAttachPin(2,0); WiFi.mode(WIFI_STA); esp_now_init(); esp_now_register_recv_cb(onRecv);} void loop(){}
