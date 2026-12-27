#include <LiquidCrystal.h>
LiquidCrystal lcd(23, 22, 21, 19, 18, 5);
void setup(){ lcd.begin(16,2); }
void loop(){ lcd.clear(); lcd.print("Warning!"); delay(400); lcd.clear(); delay(400); }
