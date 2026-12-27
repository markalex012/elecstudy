#include <LiquidCrystal.h>
LiquidCrystal lcd(23, 22, 21, 19, 18, 5);
void setup(){ lcd.begin(16,2); }
void loop(){ lcd.clear(); lcd.print("Robot wakes up"); delay(1000); lcd.clear(); lcd.print("Finds signal"); delay(1000); lcd.clear(); lcd.print("Mission start"); delay(1000); }
