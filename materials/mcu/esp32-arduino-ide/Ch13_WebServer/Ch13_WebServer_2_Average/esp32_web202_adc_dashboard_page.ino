#include <WiFi.h>
#include <WebServer.h>
WebServer server(80); const int sensorPin=34; void setup(){analogSetPinAttenuation(sensorPin, ADC_11db); WiFi.begin("YOUR_WIFI","YOUR_PASSWORD"); while(WiFi.status()!=WL_CONNECTED) delay(300); server.on("/", [](){int v=analogRead(sensorPin); String html=String("<h1>ADC</h1><p>Value: ")+v+"</p><p>Volt: "+String(v*3.3/4095.0,2)+"</p>"; server.send(200,"text/html",html);}); server.begin();} void loop(){server.handleClient();}
