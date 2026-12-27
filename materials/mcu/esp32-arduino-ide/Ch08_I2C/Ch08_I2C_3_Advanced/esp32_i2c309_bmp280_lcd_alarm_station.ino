#include <Wire.h>
#include <Adafruit_BMP280.h>
#include <LiquidCrystal_I2C.h>
Adafruit_BMP280 bmp; LiquidCrystal_I2C lcd(0x27,16,2);
void setup(){ Wire.begin(21,22); bmp.begin(0x76); lcd.init(); lcd.backlight(); }
void loop(){ float t=bmp.readTemperature(); lcd.setCursor(0,0); lcd.print("Temp: "); lcd.print(t); lcd.print("   "); lcd.setCursor(0,1); lcd.print(t>30 ? "ALARM" : "NORMAL"); lcd.print("      "); delay(700); }
