#include <Wire.h>
#include <RTClib.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
RTC_DS1307 rtc; Adafruit_SSD1306 display(128,64,&Wire,-1);
void setup(){ Serial.begin(115200); Wire.begin(21,22); rtc.begin(); display.begin(SSD1306_SWITCHCAPVCC,0x3C); }
void loop(){ DateTime now=rtc.now(); Serial.println(now.timestamp()); display.clearDisplay(); display.setTextSize(1); display.setTextColor(SSD1306_WHITE); display.setCursor(0,0); display.println(now.timestamp()); display.display(); delay(1000); }
