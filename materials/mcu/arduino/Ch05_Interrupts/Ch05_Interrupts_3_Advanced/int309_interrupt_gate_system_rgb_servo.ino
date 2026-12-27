#include <Servo.h>

Servo myServo;
const int gateButton = 2;
const int redPin = 10;
const int greenPin = 11;
volatile int gateOpen = 0;

void setup() {
  pinMode(gateButton, INPUT_PULLUP);
  pinMode(redPin, OUTPUT);
  pinMode(greenPin, OUTPUT);
  myServo.attach(9);
  Serial.begin(9600);
  attachInterrupt(digitalPinToInterrupt(gateButton), toggleGate, FALLING);
  Serial.println("Interrupt button opens or closes the gate.");
}

void loop() {
  if (gateOpen == 0) {
    myServo.write(0);
    analogWrite(redPin, 255);
    analogWrite(greenPin, 0);
    Serial.println("Gate CLOSED");
  } else {
    myServo.write(180);
    analogWrite(redPin, 0);
    analogWrite(greenPin, 255);
    Serial.println("Gate OPEN");
  }

  delay(400);
}

void toggleGate() {
  gateOpen = !gateOpen;
}
