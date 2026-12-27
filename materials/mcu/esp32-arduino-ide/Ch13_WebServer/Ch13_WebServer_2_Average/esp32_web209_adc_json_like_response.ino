#include <WiFi.h>
#include <WebServer.h>
WebServer server(80); const int sensorPin=34; void setup(){analogSetPinAttenuation(sensorPin, ADC_11db); WiFi.begin("YOUR_WIFI","YOUR_PASSWORD"); while(WiFi.status()!=WL_CONNECTED) delay(300); server.on("/data", [](){server.send(200,"application/json",String("{\"adc\":")+analogRead(sensorPin)+"}");}); server.begin();} void loop(){server.handleClient();}
