#include <WiFi.h>
#include <WebServer.h>
WebServer server(80); void setup(){Serial.begin(115200); WiFi.begin("YOUR_WIFI","YOUR_PASSWORD"); while(WiFi.status()!=WL_CONNECTED) delay(300); server.on("/", [](){server.send(200,"text/html","OK");}); server.begin(); Serial.println(WiFi.localIP());} void loop(){server.handleClient();}
