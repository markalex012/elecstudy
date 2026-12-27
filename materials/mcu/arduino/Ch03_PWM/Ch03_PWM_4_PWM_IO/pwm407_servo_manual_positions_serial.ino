#include <Servo.h>

Servo myServo;
const int leftButton = 4;
const int centerButton = 5;
const int rightButton = 6;

void setup() {
  myServo.attach(9);
  pinMode(leftButton, INPUT_PULLUP);
  pinMode(centerButton, INPUT_PULLUP);
  pinMode(rightButton, INPUT_PULLUP);
  Serial.begin(9600);
  Serial.println("Servo control: LEFT=0 deg, CENTER=90 deg, RIGHT=180 deg.");
}

void loop() {
  if (digitalRead(leftButton) == LOW) {
    myServo.write(0);
    Serial.println("Servo moved to 0 degrees");
    delay(250);
  }

  if (digitalRead(centerButton) == LOW) {
    myServo.write(90);
    Serial.println("Servo moved to 90 degrees");
    delay(250);
  }

  if (digitalRead(rightButton) == LOW) {
    myServo.write(180);
    Serial.println("Servo moved to 180 degrees");
    delay(250);
  }
}
