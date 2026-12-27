#include <LiquidCrystal.h>

LiquidCrystal lcd(7, 6, 5, 4, 3, 2);

void setup() {
  lcd.begin(16, 2);
  lcd.print("Welcome to LCD!");
}

void loop() {
  lcd.scrollDisplayLeft();
  delay(300);
}
