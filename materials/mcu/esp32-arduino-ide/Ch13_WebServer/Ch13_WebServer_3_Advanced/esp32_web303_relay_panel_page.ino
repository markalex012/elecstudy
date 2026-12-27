#include <WiFi.h>
#include <WebServer.h>
WebServer server(80); const int relayPin=27; void setup(){pinMode(relayPin,OUTPUT); WiFi.begin("YOUR_WIFI","YOUR_PASSWORD"); while(WiFi.status()!=WL_CONNECTED) delay(300); server.on("/", [](){server.send(200,"text/html","<a href=/on>ON</a> <a href=/off>OFF</a>");}); server.on("/on", [](){digitalWrite(relayPin,HIGH); server.send(200,"text/plain","Relay ON");}); server.on("/off", [](){digitalWrite(relayPin,LOW); server.send(200,"text/plain","Relay OFF");}); server.begin();} void loop(){server.handleClient();}
