#include <WiFi.h>
#include <WebServer.h>
WebServer server(80); const int sensorPin=34; void setup(){analogSetPinAttenuation(sensorPin, ADC_11db); WiFi.begin("YOUR_WIFI","YOUR_PASSWORD"); while(WiFi.status()!=WL_CONNECTED) delay(300); server.on("/", [](){String html="<meta http-equiv=refresh content=1><h1>"; html += analogRead(sensorPin); html += "</h1>"; server.send(200,"text/html",html);}); server.begin();} void loop(){server.handleClient();}
