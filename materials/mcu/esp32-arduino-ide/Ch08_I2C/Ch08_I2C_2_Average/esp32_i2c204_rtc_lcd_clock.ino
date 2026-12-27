#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <RTClib.h>
LiquidCrystal_I2C lcd(0x27,16,2);
RTC_DS1307 rtc;
void setup(){ Wire.begin(21,22); lcd.init(); lcd.backlight(); rtc.begin(); }
void loop(){ DateTime now=rtc.now(); lcd.setCursor(0,0); lcd.print("Time:        "); lcd.setCursor(6,0); lcd.print(now.hour()); lcd.print(":"); lcd.print(now.minute()); delay(500); }
