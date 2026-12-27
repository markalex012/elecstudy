#include <WiFi.h>
#include <WebServer.h>
WebServer server(80); void setup(){WiFi.begin("YOUR_WIFI","YOUR_PASSWORD"); while(WiFi.status()!=WL_CONNECTED) delay(300); server.on("/", [](){server.send(200,"text/html","<h2>ESP32 classroom page</h2>");}); server.begin();} void loop(){server.handleClient();}
