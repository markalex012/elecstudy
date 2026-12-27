#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
Adafruit_SSD1306 display(128,64,&Wire,-1);
int modeValue=0;
void setup(){ Serial.begin(115200); Wire.begin(21,22); display.begin(SSD1306_SWITCHCAPVCC,0x3C); }
void loop(){ if(Serial.available()) modeValue=Serial.parseInt(); display.clearDisplay(); display.setTextSize(2); display.setTextColor(SSD1306_WHITE); display.setCursor(0,0); display.print("Mode "); display.println(modeValue); display.display(); delay(300); }
