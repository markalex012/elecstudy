#include <WiFi.h>
const int ledPin=2; const char* ssid="YOUR_WIFI"; const char* password="YOUR_PASSWORD"; void setup(){pinMode(ledPin,OUTPUT); WiFi.begin(ssid,password);} void loop(){digitalWrite(ledPin, WiFi.status()==WL_CONNECTED); delay(300);}
