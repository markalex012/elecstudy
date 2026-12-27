#include <WiFi.h>
enum WifiState{STARTING,CONNECTING,READY}; WifiState stateValue=STARTING; void setup(){Serial.begin(115200); WiFi.begin("YOUR_WIFI","YOUR_PASSWORD"); stateValue=CONNECTING;} void loop(){if(stateValue==CONNECTING && WiFi.status()==WL_CONNECTED) stateValue=READY; Serial.println(stateValue); delay(800);}
