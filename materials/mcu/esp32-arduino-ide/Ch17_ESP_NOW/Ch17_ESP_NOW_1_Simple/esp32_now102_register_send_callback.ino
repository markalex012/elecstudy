#include <WiFi.h>
#include <esp_now.h>
void onSent(const uint8_t *mac, esp_now_send_status_t status){Serial.println(status==ESP_NOW_SEND_SUCCESS ? "Sent":"Fail");} void setup(){Serial.begin(115200); WiFi.mode(WIFI_STA); esp_now_init(); esp_now_register_send_cb(onSent);} void loop(){}
