#include <WiFi.h>
#include <WebServer.h>
WebServer server(80); int modeValue=0; const int sensorPin=34; void setup(){analogSetPinAttenuation(sensorPin, ADC_11db); WiFi.begin("YOUR_WIFI","YOUR_PASSWORD"); while(WiFi.status()!=WL_CONNECTED) delay(300); server.on("/json", [](){server.send(200,"application/json",String("{\"mode\":")+modeValue+",\"adc\":"+analogRead(sensorPin)+"}");}); server.begin();} void loop(){modeValue=(modeValue+1)%4; server.handleClient(); delay(500);}
