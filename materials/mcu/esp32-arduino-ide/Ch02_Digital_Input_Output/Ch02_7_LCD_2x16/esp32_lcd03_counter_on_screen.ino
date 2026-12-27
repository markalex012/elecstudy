#include <LiquidCrystal.h>
LiquidCrystal lcd(23, 22, 21, 19, 18, 5);
int counter = 0;
void setup(){ lcd.begin(16,2); }
void loop(){ lcd.setCursor(0,0); lcd.print("Counter:      "); lcd.setCursor(9,0); lcd.print(counter++); delay(500); }
