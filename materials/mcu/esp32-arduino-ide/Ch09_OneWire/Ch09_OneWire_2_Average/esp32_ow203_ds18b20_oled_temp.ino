#include <OneWire.h>
#include <DallasTemperature.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
OneWire oneWire(4); DallasTemperature sensors(&oneWire); Adafruit_SSD1306 display(128,64,&Wire,-1);
void setup(){ Wire.begin(21,22); sensors.begin(); display.begin(SSD1306_SWITCHCAPVCC,0x3C); }
void loop(){ sensors.requestTemperatures(); display.clearDisplay(); display.setTextSize(2); display.setTextColor(SSD1306_WHITE); display.setCursor(0,0); display.println(sensors.getTempCByIndex(0)); display.display(); delay(1000); }
