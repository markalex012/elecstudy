#include <Servo.h>

Servo myServo;
const int nextButton = 4;
const int redPin = 10;
const int greenPin = 11;
const int bluePin = 6;
const int enA = 3;
const int in1 = 8;
const int in2 = 7;
int mode = 0;
int lastButton = HIGH;

void setup() {
  myServo.attach(9);
  pinMode(redPin, OUTPUT);
  pinMode(greenPin, OUTPUT);
  pinMode(bluePin, OUTPUT);
  pinMode(enA, OUTPUT);
  pinMode(in1, OUTPUT);
  pinMode(in2, OUTPUT);
  pinMode(nextButton, INPUT_PULLUP);
  digitalWrite(in1, HIGH);
  digitalWrite(in2, LOW);
  Serial.begin(9600);
  Serial.println("Press button to switch training station mode.");
}

void loop() {
  if (digitalRead(nextButton) == LOW && lastButton == HIGH) {
    mode = mode + 1;
    if (mode > 2) {
      mode = 0;
    }

    if (mode == 0) {
      analogWrite(enA, 0);
      myServo.write(0);
      analogWrite(redPin, 255);
      analogWrite(greenPin, 0);
      analogWrite(bluePin, 0);
      Serial.println("Station mode: STOP");
    }

    if (mode == 1) {
      analogWrite(enA, 120);
      myServo.write(90);
      analogWrite(redPin, 255);
      analogWrite(greenPin, 180);
      analogWrite(bluePin, 0);
      Serial.println("Station mode: READY");
    }

    if (mode == 2) {
      analogWrite(enA, 220);
      myServo.write(180);
      analogWrite(redPin, 0);
      analogWrite(greenPin, 255);
      analogWrite(bluePin, 0);
      Serial.println("Station mode: RUN");
    }

    delay(250);
  }

  lastButton = digitalRead(nextButton);
}
