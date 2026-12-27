#include <WiFi.h>
#include <WebServer.h>
WebServer server(80); const int sensorPin=34; int counterValue=0; void setup(){analogSetPinAttenuation(sensorPin, ADC_11db); WiFi.begin("YOUR_WIFI","YOUR_PASSWORD"); while(WiFi.status()!=WL_CONNECTED) delay(300); server.on("/", [](){int v=analogRead(sensorPin); String html=String("<h1>Dashboard</h1><p>ADC ")+v+"</p><p>Counter "+counterValue+"</p>"; server.send(200,"text/html",html);}); server.begin();} void loop(){counterValue++; server.handleClient(); delay(200);}
