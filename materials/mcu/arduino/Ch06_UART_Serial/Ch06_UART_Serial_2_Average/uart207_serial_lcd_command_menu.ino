#include <LiquidCrystal.h>

LiquidCrystal lcd(7, 6, 5, 4, 3, 2);
char command;

void setup() {
  lcd.begin(16, 2);
  Serial.begin(9600);
  Serial.println("LCD menu: a=hello, b=time, c=ready");
}

void loop() {
  if (Serial.available() > 0) {
    command = Serial.read();
    lcd.clear();

    if (command == 'a') {
      lcd.setCursor(0, 0);
      lcd.print("Hello, student");
      lcd.setCursor(0, 1);
      lcd.print("Welcome!");
    }

    if (command == 'b') {
      lcd.setCursor(0, 0);
      lcd.print("Lesson time");
      lcd.setCursor(0, 1);
      lcd.print("Arduino UART");
    }

    if (command == 'c') {
      lcd.setCursor(0, 0);
      lcd.print("System ready");
      lcd.setCursor(0, 1);
      lcd.print("Let's build");
    }
  }
}
