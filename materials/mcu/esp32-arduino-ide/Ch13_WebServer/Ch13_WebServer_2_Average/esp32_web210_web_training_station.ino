#include <WiFi.h>
#include <WebServer.h>
WebServer server(80); int modeValue=0; void setup(){WiFi.begin("YOUR_WIFI","YOUR_PASSWORD"); while(WiFi.status()!=WL_CONNECTED) delay(300); server.on("/", [](){server.send(200,"text/html",String("<h1>Mode ")+modeValue+"</h1><a href=/next>Next</a>");}); server.on("/next", [](){modeValue=(modeValue+1)%4; server.send(200,"text/html",String("<h1>Mode ")+modeValue+"</h1>");}); server.begin();} void loop(){server.handleClient();}
