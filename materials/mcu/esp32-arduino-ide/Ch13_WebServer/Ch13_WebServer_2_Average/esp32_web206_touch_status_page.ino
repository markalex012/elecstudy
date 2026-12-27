#include <WiFi.h>
#include <WebServer.h>
WebServer server(80); void setup(){WiFi.begin("YOUR_WIFI","YOUR_PASSWORD"); while(WiFi.status()!=WL_CONNECTED) delay(300); server.on("/", [](){String html=String("<h1>Touch T0: ")+touchRead(T0)+"</h1>"; server.send(200,"text/html",html);}); server.begin();} void loop(){server.handleClient();}
