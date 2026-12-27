#include <LiquidCrystal.h>

LiquidCrystal lcd(7, 6, 5, 4, 3, 2);
char command;
int counter = 0;

void setup() {
  lcd.begin(16, 2);
  Serial.begin(9600);
  lcd.print("Send + or -");
}

void loop() {
  if (Serial.available() > 0) {
    command = Serial.read();

    if (command == '+') {
      counter = counter + 1;
    }

    if (command == '-') {
      counter = counter - 1;
    }

    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("Counter:");
    lcd.setCursor(0, 1);
    lcd.print(counter);
  }
}
