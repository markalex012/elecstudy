#include <WiFi.h>
#include <WebServer.h>
WebServer server(80); void setup(){WiFi.begin("YOUR_WIFI","YOUR_PASSWORD"); while(WiFi.status()!=WL_CONNECTED) delay(300); server.on("/", [](){server.send(200,"text/html","<form action=/check><input name=p><input type=submit></form>");}); server.on("/check", [](){server.send(200,"text/html", server.arg("p")=="1234" ? "OPEN":"DENIED");}); server.begin();} void loop(){server.handleClient();}
