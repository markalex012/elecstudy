#include <WiFi.h>
#include <esp_now.h>
#include <LiquidCrystal.h>
LiquidCrystal lcd(23,22,21,19,18,5); int value=0; void onRecv(const uint8_t *mac, const uint8_t *data, int len){memcpy(&value,data,sizeof(value));} void setup(){lcd.begin(16,2); WiFi.mode(WIFI_STA); esp_now_init(); esp_now_register_recv_cb(onRecv);} void loop(){lcd.setCursor(0,0); lcd.print("ESP-NOW "); lcd.print(value); lcd.print("   "); delay(100);}
