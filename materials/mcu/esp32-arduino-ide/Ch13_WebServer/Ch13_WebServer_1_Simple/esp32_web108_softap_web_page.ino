#include <WiFi.h>
#include <WebServer.h>
WebServer server(80); void setup(){WiFi.softAP("ESP32_AP","12345678"); server.on("/", [](){server.send(200,"text/html","<h1>ESP32 AP page</h1>");}); server.begin();} void loop(){server.handleClient();}
