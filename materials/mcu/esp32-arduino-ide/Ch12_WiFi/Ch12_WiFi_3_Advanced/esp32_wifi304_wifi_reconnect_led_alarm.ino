#include <WiFi.h>
const int redPin=2, greenPin=4; void setup(){pinMode(redPin,OUTPUT); pinMode(greenPin,OUTPUT); WiFi.begin("YOUR_WIFI","YOUR_PASSWORD");} void loop(){if(WiFi.status()!=WL_CONNECTED){WiFi.reconnect(); digitalWrite(redPin,HIGH); digitalWrite(greenPin,LOW);} else {digitalWrite(redPin,LOW); digitalWrite(greenPin,HIGH);} delay(1000);}
