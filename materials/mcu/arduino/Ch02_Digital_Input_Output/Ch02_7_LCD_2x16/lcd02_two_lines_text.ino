#include <LiquidCrystal.h>

LiquidCrystal lcd(7, 6, 5, 4, 3, 2);

void setup() {
  lcd.begin(16, 2);
  lcd.setCursor(0, 0);
  lcd.print("Arduino Uno");
  lcd.setCursor(0, 1);
  lcd.print("LCD 16x2 demo");
}

void loop() {
}
