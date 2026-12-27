#include <LiquidCrystal.h>
LiquidCrystal lcd(23, 22, 21, 19, 18, 5);
void setup(){ lcd.begin(16,2); lcd.print("Loading..."); }
void loop(){ lcd.setCursor(0,1); for(int i=0;i<16;i++){ lcd.print(char(255)); delay(200);} lcd.clear(); lcd.print("Done!"); delay(1000); lcd.clear(); lcd.print("Loading..."); }
