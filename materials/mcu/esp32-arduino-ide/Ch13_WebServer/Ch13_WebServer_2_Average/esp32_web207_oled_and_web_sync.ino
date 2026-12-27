#include <WiFi.h>
#include <WebServer.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
Adafruit_SSD1306 display(128,64,&Wire,-1); WebServer server(80); String messageText="Hello"; void setup(){Wire.begin(21,22); display.begin(SSD1306_SWITCHCAPVCC,0x3C); WiFi.begin("YOUR_WIFI","YOUR_PASSWORD"); while(WiFi.status()!=WL_CONNECTED) delay(300); server.on("/", [](){server.send(200,"text/html",String("<h1>")+messageText+"</h1>");}); server.begin();} void loop(){display.clearDisplay(); display.setCursor(0,0); display.setTextColor(SSD1306_WHITE); display.setTextSize(2); display.println(messageText); display.display(); server.handleClient();}
