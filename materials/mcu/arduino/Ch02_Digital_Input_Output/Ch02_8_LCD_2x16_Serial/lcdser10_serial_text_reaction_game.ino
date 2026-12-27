#include <LiquidCrystal.h>

LiquidCrystal lcd(7, 6, 5, 4, 3, 2);
const int buttonPin = 8;
String secretWord = "go";
String userWord;

void setup() {
  pinMode(buttonPin, INPUT_PULLUP);
  lcd.begin(16, 2);
  Serial.begin(9600);
  lcd.setCursor(0, 0);
  lcd.print("Type word:");
  lcd.setCursor(0, 1);
  lcd.print("go");
}

void loop() {
  if (Serial.available() > 0) {
    userWord = Serial.readStringUntil('\n');
    userWord.trim();

    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("Now press key");
    lcd.setCursor(0, 1);
    lcd.print("button!");

    while (digitalRead(buttonPin) == HIGH) {
    }

    lcd.clear();

    if (userWord == secretWord) {
      lcd.setCursor(0, 0);
      lcd.print("Word OK");
      lcd.setCursor(0, 1);
      lcd.print("Button OK");
    } else {
      lcd.setCursor(0, 0);
      lcd.print("Wrong word");
      lcd.setCursor(0, 1);
      lcd.print("Try again");
    }

    delay(1000);

    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("Type word:");
    lcd.setCursor(0, 1);
    lcd.print("go");
  }
}
