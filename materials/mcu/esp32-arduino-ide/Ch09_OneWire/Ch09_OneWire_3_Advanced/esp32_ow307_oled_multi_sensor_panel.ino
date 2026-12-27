#include <Wire.h>
#include <OneWire.h>
#include <DallasTemperature.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
OneWire oneWire(4); DallasTemperature sensors(&oneWire); Adafruit_SSD1306 display(128,64,&Wire,-1);
void setup(){ Wire.begin(21,22); sensors.begin(); display.begin(SSD1306_SWITCHCAPVCC,0x3C); }
void loop(){ sensors.requestTemperatures(); display.clearDisplay(); display.setTextSize(1); display.setTextColor(SSD1306_WHITE); for(int i=0;i<sensors.getDeviceCount() && i<4;i++){ display.setCursor(0,i*12); display.print("T"); display.print(i); display.print(": "); display.println(sensors.getTempCByIndex(i)); } display.display(); delay(1000); }
