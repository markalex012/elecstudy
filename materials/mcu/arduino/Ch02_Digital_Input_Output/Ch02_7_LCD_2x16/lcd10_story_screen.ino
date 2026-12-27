#include <LiquidCrystal.h>

LiquidCrystal lcd(7, 6, 5, 4, 3, 2);

void setup() {
  lcd.begin(16, 2);
}

void loop() {
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Robot wakes up");
  lcd.setCursor(0, 1);
  lcd.print("Good morning!");
  delay(1500);

  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Robot studies");
  lcd.setCursor(0, 1);
  lcd.print("Arduino LCD");
  delay(1500);

  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Robot says:");
  lcd.setCursor(0, 1);
  lcd.print("Lets build!");
  delay(1500);
}
