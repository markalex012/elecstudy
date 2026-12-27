#include <WiFi.h>
#include <WebServer.h>
WebServer server(80); String nameText=""; void setup(){WiFi.begin("YOUR_WIFI","YOUR_PASSWORD"); while(WiFi.status()!=WL_CONNECTED) delay(300); server.on("/", [](){server.send(200,"text/html","<form action=/send><input name=name><input type=submit></form>");}); server.on("/send", [](){nameText=server.arg("name"); server.send(200,"text/html",String("Hello ")+nameText);}); server.begin();} void loop(){server.handleClient();}
