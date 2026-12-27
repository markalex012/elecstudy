#include <LiquidCrystal.h>

LiquidCrystal lcd(7, 6, 5, 4, 3, 2);
String command;

void setup() {
  lcd.begin(16, 2);
  Serial.begin(9600);
  Serial.println("Send STATUS:IDLE STATUS:RUN STATUS:ALARM");
}

void loop() {
  if (Serial.available() > 0) {
    command = Serial.readStringUntil('\n');
    command.trim();

    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("System status:");
    lcd.setCursor(0, 1);

    if (command == "STATUS:IDLE") {
      lcd.print("IDLE");
      Serial.println("LCD = IDLE");
    }

    if (command == "STATUS:RUN") {
      lcd.print("RUN");
      Serial.println("LCD = RUN");
    }

    if (command == "STATUS:ALARM") {
      lcd.print("ALARM");
      Serial.println("LCD = ALARM");
    }
  }
}
