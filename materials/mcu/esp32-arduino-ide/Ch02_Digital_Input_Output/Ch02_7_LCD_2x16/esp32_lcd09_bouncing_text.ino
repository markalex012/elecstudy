#include <LiquidCrystal.h>
LiquidCrystal lcd(23, 22, 21, 19, 18, 5);
void setup(){ lcd.begin(16,2); }
void loop(){ for(int i=0;i<11;i++){ lcd.clear(); lcd.setCursor(i,0); lcd.print("BALL"); delay(160);} for(int i=10;i>=0;i--){ lcd.clear(); lcd.setCursor(i,1); lcd.print("BALL"); delay(160);} }
