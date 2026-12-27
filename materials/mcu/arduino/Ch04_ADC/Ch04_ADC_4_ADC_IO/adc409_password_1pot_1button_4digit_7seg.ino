#include <SevSeg.h>

SevSeg sevseg;

const int potPin = A0;
const int selectButton = A1;
const int checkButton = A2;
const int ledPin = A3;
int secret[4] = {2, 4, 6, 8};
int entered[4] = {0, 0, 0, 0};
int index = 0;
int lastSelect = HIGH;
int lastCheck = HIGH;
unsigned long lastPrint = 0;

void setup() {
  byte numDigits = 4;
  byte digitPins[] = {2, 3, 4, 5};
  byte segmentPins[] = {6, 7, 8, 9, 10, 11, 12, 13};
  bool resistorsOnSegments = true;
  byte hardwareConfig = COMMON_CATHODE;
  bool updateWithDelays = false;
  bool leadingZeros = true;
  bool disableDecPoint = true;

  pinMode(selectButton, INPUT_PULLUP);
  pinMode(checkButton, INPUT_PULLUP);
  pinMode(ledPin, OUTPUT);
  sevseg.begin(hardwareConfig, numDigits, digitPins, segmentPins, resistorsOnSegments, updateWithDelays, leadingZeros, disableDecPoint);
  sevseg.setBrightness(90);

  Serial.begin(9600);
  Serial.println("Use one potentiometer to choose a digit. Press SELECT to store it. Press CHECK to test password.");
}

void loop() {
  int currentDigit = map(analogRead(potPin), 0, 1023, 0, 9);
  int displayNumber = entered[0] * 1000 + entered[1] * 100 + entered[2] * 10 + entered[3];
  displayNumber = displayNumber;
  sevseg.setNumber(displayNumber, 0);
  sevseg.refreshDisplay();

  if (millis() - lastPrint > 1000) {
    Serial.print("Current digit = ");
    Serial.print(currentDigit);
    Serial.print("  Position = ");
    Serial.println(index + 1);
    lastPrint = millis();
  }

  if (digitalRead(selectButton) == LOW && lastSelect == HIGH) {
    entered[index] = currentDigit;
    index = index + 1;
    if (index > 3) {
      index = 0;
    }
    Serial.println("Digit stored");
    delay(250);
  }

  if (digitalRead(checkButton) == LOW && lastCheck == HIGH) {
    if (entered[0] == secret[0] && entered[1] == secret[1] && entered[2] == secret[2] && entered[3] == secret[3]) {
      Serial.println("Password correct");
      digitalWrite(ledPin, HIGH);
    } else {
      Serial.println("Password wrong");
      digitalWrite(ledPin, LOW);
    }
    delay(300);
  }

  lastSelect = digitalRead(selectButton);
  lastCheck = digitalRead(checkButton);
}
