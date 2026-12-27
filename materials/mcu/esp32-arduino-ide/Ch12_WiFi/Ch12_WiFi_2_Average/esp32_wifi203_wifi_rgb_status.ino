#include <WiFi.h>
const int redPin=2, greenPin=4; void setup(){pinMode(redPin,OUTPUT); pinMode(greenPin,OUTPUT); WiFi.begin("YOUR_WIFI","YOUR_PASSWORD");} void loop(){bool ok=WiFi.status()==WL_CONNECTED; digitalWrite(greenPin,ok); digitalWrite(redPin,!ok); delay(400);}
