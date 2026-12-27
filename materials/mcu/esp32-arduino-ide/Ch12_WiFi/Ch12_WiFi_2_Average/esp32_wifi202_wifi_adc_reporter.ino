#include <WiFi.h>
const int sensorPin=34; void setup(){Serial.begin(115200); analogSetPinAttenuation(sensorPin, ADC_11db); WiFi.begin("YOUR_WIFI","YOUR_PASSWORD"); while(WiFi.status()!=WL_CONNECTED) delay(300);} void loop(){Serial.print("WiFi ADC "); Serial.println(analogRead(sensorPin)); delay(1000);}
