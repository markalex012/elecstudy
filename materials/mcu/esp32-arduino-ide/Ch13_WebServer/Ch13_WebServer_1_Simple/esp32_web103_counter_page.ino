#include <WiFi.h>
#include <WebServer.h>
WebServer server(80); int counterValue=0; void setup(){WiFi.begin("YOUR_WIFI","YOUR_PASSWORD"); while(WiFi.status()!=WL_CONNECTED) delay(300); server.on("/", [](){server.send(200,"text/html",String("<h1>Counter ")+counterValue+"</h1>");}); server.begin();} void loop(){counterValue++; server.handleClient(); delay(200);}
