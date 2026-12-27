#include <WiFi.h>
#include <WebServer.h>
#include <LiquidCrystal.h>
LiquidCrystal lcd(23,22,21,19,18,5); WebServer server(80); String lineText="Ready"; void setup(){lcd.begin(16,2); WiFi.begin("YOUR_WIFI","YOUR_PASSWORD"); while(WiFi.status()!=WL_CONNECTED) delay(300); server.on("/", [](){server.send(200,"text/html",String("<h1>")+lineText+"</h1>");}); server.on("/a", [](){lineText="Mode A"; server.send(200,"text/plain","A");}); server.on("/b", [](){lineText="Mode B"; server.send(200,"text/plain","B");}); server.begin();} void loop(){lcd.setCursor(0,0); lcd.print(lineText); lcd.print("      "); server.handleClient();}
