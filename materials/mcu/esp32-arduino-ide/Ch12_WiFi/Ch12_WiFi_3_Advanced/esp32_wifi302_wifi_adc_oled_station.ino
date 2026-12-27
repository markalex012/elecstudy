#include <WiFi.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
Adafruit_SSD1306 display(128,64,&Wire,-1); const int sensorPin=34; void setup(){analogSetPinAttenuation(sensorPin, ADC_11db); Wire.begin(21,22); display.begin(SSD1306_SWITCHCAPVCC,0x3C); WiFi.begin("YOUR_WIFI","YOUR_PASSWORD");} void loop(){display.clearDisplay(); display.setCursor(0,0); display.setTextColor(SSD1306_WHITE); display.setTextSize(1); display.print("WiFi "); display.println(WiFi.status()==WL_CONNECTED ? "OK":"NO"); display.print("ADC "); display.println(analogRead(sensorPin)); display.display(); delay(500);}
