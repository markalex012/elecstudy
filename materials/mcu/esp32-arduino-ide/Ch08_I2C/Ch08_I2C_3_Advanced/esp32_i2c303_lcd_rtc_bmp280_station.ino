#include <Wire.h>
#include <RTClib.h>
#include <LiquidCrystal_I2C.h>
#include <Adafruit_BMP280.h>
RTC_DS1307 rtc; LiquidCrystal_I2C lcd(0x27,16,2); Adafruit_BMP280 bmp;
void setup(){ Wire.begin(21,22); rtc.begin(); bmp.begin(0x76); lcd.init(); lcd.backlight(); }
void loop(){ DateTime now=rtc.now(); lcd.setCursor(0,0); lcd.print(now.hour()); lcd.print(":"); lcd.print(now.minute()); lcd.print(" T:"); lcd.print(bmp.readTemperature(),1); lcd.setCursor(0,1); lcd.print("P:"); lcd.print(bmp.readPressure()/100.0,0); lcd.print(" hPa   "); delay(1000); }
