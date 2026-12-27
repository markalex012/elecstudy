#include <LiquidCrystal.h>

LiquidCrystal lcd(7, 6, 5, 4, 3, 2);
const int button1 = 8;
const int button2 = 9;

void setup() {
  pinMode(button1, INPUT_PULLUP);
  pinMode(button2, INPUT_PULLUP);
  lcd.begin(16, 2);
}

void loop() {
  if (digitalRead(button1) == LOW) {
    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("Menu 1");
    lcd.setCursor(0, 1);
    lcd.print("LED chapter");
    delay(250);
  }

  if (digitalRead(button2) == LOW) {
    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("Menu 2");
    lcd.setCursor(0, 1);
    lcd.print("LCD chapter");
    delay(250);
  }
}
