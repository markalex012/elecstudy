#include <LiquidCrystal.h>

LiquidCrystal lcd(7, 6, 5, 4, 3, 2);
int seconds = 0;

void setup() {
  lcd.begin(16, 2);
  lcd.setCursor(0, 0);
  lcd.print("Simple Clock");
}

void loop() {
  lcd.setCursor(0, 1);
  lcd.print("Sec:           ");
  lcd.setCursor(5, 1);
  lcd.print(seconds);
  seconds = seconds + 1;
  delay(1000);
}
