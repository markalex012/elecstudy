#include <WiFi.h>
#include <esp_now.h>
#include <ESP32Servo.h>
Servo myServo; int angleValue=90; void onRecv(const uint8_t *mac, const uint8_t *data, int len){memcpy(&angleValue,data,sizeof(angleValue)); myServo.write(constrain(angleValue,0,180));} void setup(){myServo.attach(13); WiFi.mode(WIFI_STA); esp_now_init(); esp_now_register_recv_cb(onRecv);} void loop(){}
