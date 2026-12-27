#include <LiquidCrystal.h>

LiquidCrystal lcd(7, 6, 5, 4, 3, 2);
const int buttonPin = 8;

void setup() {
  pinMode(buttonPin, INPUT_PULLUP);
  lcd.begin(16, 2);
}

void loop() {
  if (digitalRead(buttonPin) == LOW) {
    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("Button Pressed");
    lcd.setCursor(0, 1);
    lcd.print("Great job!");
    delay(250);
  } else {
    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("Press button");
    lcd.setCursor(0, 1);
    lcd.print("to continue");
    delay(250);
  }
}
