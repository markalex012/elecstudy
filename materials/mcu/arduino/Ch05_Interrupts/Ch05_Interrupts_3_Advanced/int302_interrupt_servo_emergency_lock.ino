#include <Servo.h>

Servo myServo;
const int interruptButton = 2;
const int sensorPin = A0;
volatile int locked = 0;

void setup() {
  pinMode(interruptButton, INPUT_PULLUP);
  myServo.attach(9);
  Serial.begin(9600);
  attachInterrupt(digitalPinToInterrupt(interruptButton), toggleLock, FALLING);
  Serial.println("Interrupt button locks or unlocks the servo.");
}

void loop() {
  int angle = map(analogRead(sensorPin), 0, 1023, 0, 180);

  if (locked == 0) {
    myServo.write(angle);
    Serial.print("Servo follows ADC angle = ");
    Serial.println(angle);
  } else {
    myServo.write(90);
    Serial.println("Servo locked at 90 degrees");
  }

  delay(150);
}

void toggleLock() {
  locked = !locked;
}
