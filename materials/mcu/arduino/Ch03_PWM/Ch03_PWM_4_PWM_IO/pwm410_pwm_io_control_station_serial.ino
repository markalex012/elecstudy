#include <Servo.h>

Servo myServo;
const int redPin = 10;
const int greenPin = 11;
const int bluePin = 6;
const int nextButton = 4;
int mode = 0;
int lastButton = HIGH;

void setup() {
  myServo.attach(9);
  pinMode(redPin, OUTPUT);
  pinMode(greenPin, OUTPUT);
  pinMode(bluePin, OUTPUT);
  pinMode(nextButton, INPUT_PULLUP);
  Serial.begin(9600);
  Serial.println("Control station: press button to switch between CLOSED, READY and OPEN states.");
}

void loop() {
  if (digitalRead(nextButton) == LOW && lastButton == HIGH) {
    mode = mode + 1;
    if (mode > 2) {
      mode = 0;
    }

    if (mode == 0) {
      myServo.write(0);
      analogWrite(redPin, 255);
      analogWrite(greenPin, 0);
      analogWrite(bluePin, 0);
      Serial.println("State: CLOSED");
    }

    if (mode == 1) {
      myServo.write(90);
      analogWrite(redPin, 255);
      analogWrite(greenPin, 180);
      analogWrite(bluePin, 0);
      Serial.println("State: READY");
    }

    if (mode == 2) {
      myServo.write(180);
      analogWrite(redPin, 0);
      analogWrite(greenPin, 255);
      analogWrite(bluePin, 0);
      Serial.println("State: OPEN");
    }

    delay(200);
  }

  lastButton = digitalRead(nextButton);
}
