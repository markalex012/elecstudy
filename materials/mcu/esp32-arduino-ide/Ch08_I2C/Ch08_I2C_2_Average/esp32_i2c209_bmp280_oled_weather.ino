#include <Wire.h>
#include <Adafruit_BMP280.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
Adafruit_BMP280 bmp; Adafruit_SSD1306 display(128,64,&Wire,-1);
void setup(){ Wire.begin(21,22); bmp.begin(0x76); display.begin(SSD1306_SWITCHCAPVCC,0x3C); }
void loop(){ display.clearDisplay(); display.setTextSize(1); display.setTextColor(SSD1306_WHITE); display.setCursor(0,0); display.print("Temp: "); display.println(bmp.readTemperature()); display.print("Press: "); display.println(bmp.readPressure()/100.0); display.display(); delay(1000); }
