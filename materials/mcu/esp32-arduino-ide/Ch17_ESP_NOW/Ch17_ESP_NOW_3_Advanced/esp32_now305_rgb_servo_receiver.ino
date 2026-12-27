#include <WiFi.h>
#include <esp_now.h>
#include <ESP32Servo.h>
typedef struct { int color; int angle; } Packet; Packet packet; Servo myServo; void onRecv(const uint8_t *mac, const uint8_t *data, int len){memcpy(&packet,data,sizeof(packet)); myServo.write(packet.angle); digitalWrite(2,packet.color==0); digitalWrite(4,packet.color==1); digitalWrite(5,packet.color==2);} void setup(){pinMode(2,OUTPUT); pinMode(4,OUTPUT); pinMode(5,OUTPUT); myServo.attach(13); WiFi.mode(WIFI_STA); esp_now_init(); esp_now_register_recv_cb(onRecv);} void loop(){}
