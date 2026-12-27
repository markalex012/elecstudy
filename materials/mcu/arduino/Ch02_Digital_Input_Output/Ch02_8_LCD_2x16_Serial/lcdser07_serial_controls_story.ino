#include <LiquidCrystal.h>

LiquidCrystal lcd(7, 6, 5, 4, 3, 2);
char command;

void setup() {
  lcd.begin(16, 2);
  Serial.begin(9600);
  lcd.print("a b c from PC");
}

void loop() {
  if (Serial.available() > 0) {
    command = Serial.read();
    lcd.clear();

    if (command == 'a') {
      lcd.setCursor(0, 0);
      lcd.print("Robot wakes");
      lcd.setCursor(0, 1);
      lcd.print("Good morning");
    }

    if (command == 'b') {
      lcd.setCursor(0, 0);
      lcd.print("Robot walks");
      lcd.setCursor(0, 1);
      lcd.print("Step by step");
    }

    if (command == 'c') {
      lcd.setCursor(0, 0);
      lcd.print("Robot sleeps");
      lcd.setCursor(0, 1);
      lcd.print("Good night");
    }
  }
}
