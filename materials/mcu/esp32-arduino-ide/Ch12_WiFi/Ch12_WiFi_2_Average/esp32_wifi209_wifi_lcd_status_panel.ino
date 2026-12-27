#include <WiFi.h>
#include <LiquidCrystal.h>
LiquidCrystal lcd(23,22,21,19,18,5); void setup(){lcd.begin(16,2); WiFi.begin("YOUR_WIFI","YOUR_PASSWORD");} void loop(){lcd.setCursor(0,0); lcd.print(WiFi.status()==WL_CONNECTED ? "WiFi OK " : "Connecting"); lcd.setCursor(0,1); lcd.print(WiFi.localIP()); lcd.print("   "); delay(1000);}
