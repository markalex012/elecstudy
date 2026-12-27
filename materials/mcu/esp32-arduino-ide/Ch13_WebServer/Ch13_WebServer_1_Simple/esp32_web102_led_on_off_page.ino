#include <WiFi.h>
#include <WebServer.h>
WebServer server(80); const int ledPin=2; void setup(){pinMode(ledPin,OUTPUT); WiFi.begin("YOUR_WIFI","YOUR_PASSWORD"); while(WiFi.status()!=WL_CONNECTED) delay(300); server.on("/", [](){server.send(200,"text/html","<a href=/on>ON</a> <a href=/off>OFF</a>");}); server.on("/on", [](){digitalWrite(ledPin,HIGH); server.send(200,"text/plain","LED ON");}); server.on("/off", [](){digitalWrite(ledPin,LOW); server.send(200,"text/plain","LED OFF");}); server.begin();} void loop(){server.handleClient();}
