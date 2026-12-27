#include <LiquidCrystal.h>

LiquidCrystal lcd(7, 6, 5, 4, 3, 2);
int position = 0;
int direction = 1;

void setup() {
  lcd.begin(16, 2);
}

void loop() {
  lcd.clear();
  lcd.setCursor(position, 1);
  lcd.print("GO");
  delay(180);

  position = position + direction;

  if (position == 14) {
    direction = -1;
  }

  if (position == 0) {
    direction = 1;
  }
}
