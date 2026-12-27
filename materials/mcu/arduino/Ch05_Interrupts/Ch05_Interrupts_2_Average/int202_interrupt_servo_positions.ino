#include <Servo.h>

Servo myServo;
const int buttonPin = 2;
volatile int positionIndex = 0;
int angles[4] = {0, 60, 120, 180};

void setup() {
  pinMode(buttonPin, INPUT_PULLUP);
  myServo.attach(9);
  Serial.begin(9600);
  attachInterrupt(digitalPinToInterrupt(buttonPin), nextPosition, FALLING);
  Serial.println("Press interrupt button to move servo to next position.");
}

void loop() {
  myServo.write(angles[positionIndex]);
  Serial.print("Servo angle = ");
  Serial.println(angles[positionIndex]);
  delay(500);
}

void nextPosition() {
  positionIndex++;
  if (positionIndex > 3) {
    positionIndex = 0;
  }
}
