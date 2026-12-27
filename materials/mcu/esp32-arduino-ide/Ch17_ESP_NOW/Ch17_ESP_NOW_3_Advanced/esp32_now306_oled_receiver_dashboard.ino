#include <WiFi.h>
#include <esp_now.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
Adafruit_SSD1306 display(128,64,&Wire,-1); int value=0; void onRecv(const uint8_t *mac, const uint8_t *data, int len){memcpy(&value,data,sizeof(value));} void setup(){Wire.begin(21,22); display.begin(SSD1306_SWITCHCAPVCC,0x3C); WiFi.mode(WIFI_STA); esp_now_init(); esp_now_register_recv_cb(onRecv);} void loop(){display.clearDisplay(); display.setCursor(0,0); display.setTextColor(SSD1306_WHITE); display.setTextSize(2); display.println(value); display.display(); delay(100);}
