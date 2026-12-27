#include <WiFi.h>
#include <esp_now.h>
unsigned long sampleId=0; int value=0; void onRecv(const uint8_t *mac, const uint8_t *data, int len){memcpy(&value,data,sizeof(value)); Serial.print("ID="); Serial.print(sampleId++); Serial.print(",VAL="); Serial.println(value);} void setup(){Serial.begin(115200); WiFi.mode(WIFI_STA); esp_now_init(); esp_now_register_recv_cb(onRecv);} void loop(){}
