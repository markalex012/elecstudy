#include <LiquidCrystal.h>

LiquidCrystal lcd(7, 6, 5, 4, 3, 2);
String text;

void setup() {
  pinMode(8, OUTPUT);
  lcd.begin(16, 2);
  Serial.begin(9600);
  Serial.println("Type any text. Type LIGHT to flash LED.");
}

void loop() {
  if (Serial.available() > 0) {
    text = Serial.readStringUntil('\n');
    text.trim();

    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("Message:");
    lcd.setCursor(0, 1);
    lcd.print(text);

    if (text == "LIGHT") {
      digitalWrite(8, HIGH);
      delay(300);
      digitalWrite(8, LOW);
      Serial.println("LED flashed");
    } else {
      Serial.print("LCD shows: ");
      Serial.println(text);
    }
  }
}
