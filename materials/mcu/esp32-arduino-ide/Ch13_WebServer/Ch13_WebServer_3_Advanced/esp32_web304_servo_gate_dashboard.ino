#include <WiFi.h>
#include <WebServer.h>
#include <ESP32Servo.h>
WebServer server(80); Servo myServo; bool openState=false; String page(){return String("<h1>Gate ")+(openState?"OPEN":"CLOSED")+"</h1><a href=/toggle>Toggle</a>";} void setup(){myServo.attach(13); WiFi.begin("YOUR_WIFI","YOUR_PASSWORD"); while(WiFi.status()!=WL_CONNECTED) delay(300); server.on("/", [](){server.send(200,"text/html",page());}); server.on("/toggle", [](){openState=!openState; myServo.write(openState?180:0); server.send(200,"text/html",page());}); server.begin();} void loop(){server.handleClient();}
