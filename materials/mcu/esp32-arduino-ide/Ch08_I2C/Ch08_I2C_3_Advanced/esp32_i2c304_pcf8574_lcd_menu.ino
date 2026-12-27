#include <Wire.h>
#include <LiquidCrystal_I2C.h>
LiquidCrystal_I2C lcd(0x27,16,2);
void setup(){ Wire.begin(21,22); lcd.init(); lcd.backlight(); }
void loop(){ Wire.requestFrom(0x20,1); if(Wire.available()){ byte value=Wire.read(); lcd.setCursor(0,0); lcd.print("PCF: "); lcd.print(value, BIN); lcd.print("    "); } delay(300); }
