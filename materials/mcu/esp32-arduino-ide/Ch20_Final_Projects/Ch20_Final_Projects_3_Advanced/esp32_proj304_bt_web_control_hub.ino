#include <BluetoothSerial.h>
#include <WiFi.h>
#include <WebServer.h>
BluetoothSerial SerialBT; WebServer server(80); bool ledState=false; void setup(){pinMode(2,OUTPUT); SerialBT.begin("ESP32_BT"); WiFi.begin("YOUR_WIFI","YOUR_PASSWORD"); while(WiFi.status()!=WL_CONNECTED) delay(300); server.on("/", [](){server.send(200,"text/html",String("<h1>LED ")+(ledState?"ON":"OFF")+"</h1>");}); server.begin();} void loop(){if(SerialBT.available()){char c=SerialBT.read(); if(c=='1'){ledState=true; digitalWrite(2,HIGH);} if(c=='0'){ledState=false; digitalWrite(2,LOW);}} server.handleClient();}
