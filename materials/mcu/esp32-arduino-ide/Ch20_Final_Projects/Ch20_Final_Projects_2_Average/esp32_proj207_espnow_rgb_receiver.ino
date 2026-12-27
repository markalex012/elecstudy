#include <WiFi.h>
#include <esp_now.h>
typedef struct { int r; int g; int b; } Packet;
Packet packet;
void onRecv(const uint8_t *mac, const uint8_t *data, int len) {
  memcpy(&packet, data, sizeof(packet));
  ledcWrite(0, packet.r);
  ledcWrite(1, packet.g);
  ledcWrite(2, packet.b);
}
void setup() {
  ledcSetup(0, 5000, 8);
  ledcSetup(1, 5000, 8);
  ledcSetup(2, 5000, 8);
  ledcAttachPin(2, 0);
  ledcAttachPin(4, 1);
  ledcAttachPin(5, 2);
  WiFi.mode(WIFI_STA);
  esp_now_init();
  esp_now_register_recv_cb(onRecv);
}
void loop() {
}
