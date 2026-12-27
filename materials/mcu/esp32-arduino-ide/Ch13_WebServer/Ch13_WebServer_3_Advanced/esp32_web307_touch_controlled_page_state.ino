#include <WiFi.h>
#include <WebServer.h>
WebServer server(80); String stateText="IDLE"; void setup(){WiFi.begin("YOUR_WIFI","YOUR_PASSWORD"); while(WiFi.status()!=WL_CONNECTED) delay(300); server.on("/", [](){server.send(200,"text/html",String("<h1>")+stateText+"</h1>");}); server.begin();} void loop(){if(touchRead(T0)<40) stateText="Touched"; server.handleClient();}
