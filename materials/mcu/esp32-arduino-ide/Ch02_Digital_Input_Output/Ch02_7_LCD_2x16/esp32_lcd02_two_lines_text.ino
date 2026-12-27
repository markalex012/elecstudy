#include <LiquidCrystal.h>
LiquidCrystal lcd(23, 22, 21, 19, 18, 5);
void setup(){ lcd.begin(16,2); lcd.setCursor(0,0); lcd.print("ESP32 WROOM"); lcd.setCursor(0,1); lcd.print("LCD 4-bit mode"); }
void loop(){}
