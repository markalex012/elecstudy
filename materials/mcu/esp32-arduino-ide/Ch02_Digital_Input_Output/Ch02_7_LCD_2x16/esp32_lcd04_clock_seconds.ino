#include <LiquidCrystal.h>
LiquidCrystal lcd(23, 22, 21, 19, 18, 5);
unsigned long startTime;
void setup(){ lcd.begin(16,2); startTime = millis(); }
void loop(){ lcd.setCursor(0,0); lcd.print("Seconds:      "); lcd.setCursor(9,0); lcd.print((millis()-startTime)/1000); delay(200); }
