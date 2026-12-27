#include <LiquidCrystal.h>

LiquidCrystal lcd(7, 6, 5, 4, 3, 2);
int position = 0;

void setup() {
  lcd.begin(16, 2);
}

void loop() {
  lcd.clear();
  lcd.setCursor(position, 0);
  lcd.print("UNO");
  delay(250);

  position = position + 1;
  if (position > 13) {
    position = 0;
  }
}
