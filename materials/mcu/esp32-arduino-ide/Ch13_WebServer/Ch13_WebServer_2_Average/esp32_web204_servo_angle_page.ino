#include <WiFi.h>
#include <WebServer.h>
#include <ESP32Servo.h>
WebServer server(80); Servo myServo; int angleValue=90; String page(){return String("<h1>Servo ")+angleValue+"</h1><a href=/0>0</a> <a href=/90>90</a> <a href=/180>180</a>";} void setup(){myServo.attach(13); WiFi.begin("YOUR_WIFI","YOUR_PASSWORD"); while(WiFi.status()!=WL_CONNECTED) delay(300); server.on("/", [](){server.send(200,"text/html",page());}); server.on("/0", [](){angleValue=0; myServo.write(angleValue); server.send(200,"text/html",page());}); server.on("/90", [](){angleValue=90; myServo.write(angleValue); server.send(200,"text/html",page());}); server.on("/180", [](){angleValue=180; myServo.write(angleValue); server.send(200,"text/html",page());}); server.begin();} void loop(){server.handleClient();}
