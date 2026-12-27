#include <LiquidCrystal.h>

LiquidCrystal lcd(7, 6, 5, 4, 3, 2);
char data;

void setup() {
  lcd.begin(16, 2);
  Serial.begin(9600);
  lcd.print("Type a char:");
}

void loop() {
  if (Serial.available() > 0) {
    data = Serial.read();
    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("You typed:");
    lcd.setCursor(0, 1);
    lcd.print(data);
  }
}
