#include <WiFi.h>
const int ledPin=2; void setup(){Serial.begin(115200); pinMode(ledPin,OUTPUT); WiFi.begin("YOUR_WIFI","YOUR_PASSWORD");} void loop(){digitalWrite(ledPin, WiFi.status()==WL_CONNECTED); Serial.println(WiFi.status()); delay(1000);}
