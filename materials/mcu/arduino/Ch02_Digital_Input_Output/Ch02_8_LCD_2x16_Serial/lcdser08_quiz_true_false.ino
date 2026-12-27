#include <LiquidCrystal.h>

LiquidCrystal lcd(7, 6, 5, 4, 3, 2);
const int trueButton = 8;
const int falseButton = 9;

void setup() {
  pinMode(trueButton, INPUT_PULLUP);
  pinMode(falseButton, INPUT_PULLUP);
  lcd.begin(16, 2);
  lcd.setCursor(0, 0);
  lcd.print("Arduino is");
  lcd.setCursor(0, 1);
  lcd.print("a microboard?");
}

void loop() {
  if (digitalRead(trueButton) == LOW) {
    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("Correct!");
    lcd.setCursor(0, 1);
    lcd.print("Well done");
    delay(500);
  }

  if (digitalRead(falseButton) == LOW) {
    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("Try again");
    lcd.setCursor(0, 1);
    lcd.print("Read lesson");
    delay(500);
  }
}
