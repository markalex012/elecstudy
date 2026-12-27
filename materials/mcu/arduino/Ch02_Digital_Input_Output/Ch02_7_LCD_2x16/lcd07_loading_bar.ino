#include <LiquidCrystal.h>

LiquidCrystal lcd(7, 6, 5, 4, 3, 2);
int i;

void setup() {
  lcd.begin(16, 2);
  lcd.setCursor(0, 0);
  lcd.print("Loading...");
}

void loop() {
  lcd.setCursor(0, 1);

  for (i = 0; i < 16; i++) {
    lcd.print((char)255);
    delay(250);
  }

  delay(600);
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Loading...");
}
