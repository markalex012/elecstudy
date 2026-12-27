#include <SevSeg.h>

SevSeg sevseg;

const int pot1 = A0;
const int pot2 = A1;
const int pot3 = A2;
const int pot4 = A3;
const int checkButton = A4;
const int ledPin = A5;
int secret[4] = {1, 5, 3, 8};
int entered[4];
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

  pinMode(checkButton, INPUT_PULLUP);
  pinMode(ledPin, OUTPUT);
  sevseg.begin(hardwareConfig, numDigits, digitPins, segmentPins, resistorsOnSegments, updateWithDelays, leadingZeros, disableDecPoint);
  sevseg.setBrightness(90);

  Serial.begin(9600);
  Serial.println("Turn 4 potentiometers to choose 4 digits, then press the button to check the password.");
}

void loop() {
  entered[0] = map(analogRead(pot1), 0, 1023, 0, 9);
  entered[1] = map(analogRead(pot2), 0, 1023, 0, 9);
  entered[2] = map(analogRead(pot3), 0, 1023, 0, 9);
  entered[3] = map(analogRead(pot4), 0, 1023, 0, 9);

  int displayNumber = entered[0] * 1000 + entered[1] * 100 + entered[2] * 10 + entered[3];
  sevseg.setNumber(displayNumber, 0);
  sevseg.refreshDisplay();

  if (millis() - lastPrint > 1000) {
    Serial.print("Entered: ");
    Serial.print(entered[0]);
    Serial.print(entered[1]);
    Serial.print(entered[2]);
    Serial.println(entered[3]);
    lastPrint = millis();
  }

  if (digitalRead(checkButton) == LOW) {
    if (entered[0] == secret[0] && entered[1] == secret[1] && entered[2] == secret[2] && entered[3] == secret[3]) {
      Serial.println("Password correct");
      digitalWrite(ledPin, HIGH);
    } else {
      Serial.println("Password wrong");
      digitalWrite(ledPin, LOW);
    }
    delay(300);
  }
}
