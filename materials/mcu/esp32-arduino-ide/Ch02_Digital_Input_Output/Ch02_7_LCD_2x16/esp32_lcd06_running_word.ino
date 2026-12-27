#include <LiquidCrystal.h>
LiquidCrystal lcd(23, 22, 21, 19, 18, 5);
void setup(){ lcd.begin(16,2); }
void loop(){ for(int i=0;i<12;i++){ lcd.clear(); lcd.setCursor(i,0); lcd.print("ESP32"); delay(200);} }
