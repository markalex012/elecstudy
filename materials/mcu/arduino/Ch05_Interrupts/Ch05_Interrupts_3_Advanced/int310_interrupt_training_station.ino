#include <Servo.h>

Servo myServo;
const int interruptButton = 2;
const int ledPin = 9;
const int buzzerPin = 8;
volatile int stationMode = 0;

void setup() {
  pinMode(interruptButton, INPUT_PULLUP);
  pinMode(ledPin, OUTPUT);
  pinMode(buzzerPin, OUTPUT);
  myServo.attach(10);
  Serial.begin(9600);
  attachInterrupt(digitalPinToInterrupt(interruptButton), nextStationMode, FALLING);
  Serial.println("Interrupt button cycles through training station modes.");
}

void loop() {
  if (stationMode == 0) {
    analogWrite(ledPin, 0);
    noTone(buzzerPin);
    myServo.write(0);
    Serial.println("Mode 0: IDLE");
  }

  if (stationMode == 1) {
    analogWrite(ledPin, 120);
    tone(buzzerPin, 600);
    myServo.write(90);
    Serial.println("Mode 1: READY");
  }

  if (stationMode == 2) {
    analogWrite(ledPin, 255);
    tone(buzzerPin, 1200);
    myServo.write(180);
    Serial.println("Mode 2: ACTIVE");
  }

  delay(400);
}

void nextStationMode() {
  stationMode++;
  if (stationMode > 2) {
    stationMode = 0;
  }
}
