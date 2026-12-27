#include <WiFi.h>
#include <WebServer.h>
WebServer server(80); const int ledPin=2; void setup(){pinMode(ledPin,OUTPUT); WiFi.begin("YOUR_WIFI","YOUR_PASSWORD"); while(WiFi.status()!=WL_CONNECTED) delay(300); server.on("/", [](){server.send(200,"text/html","<button onclick=\"location.href='/toggle'\">Toggle</button>");}); server.on("/toggle", [](){digitalWrite(ledPin,!digitalRead(ledPin)); server.send(200,"text/plain","Toggled");}); server.begin();} void loop(){server.handleClient();}
