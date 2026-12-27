#include <Servo.h>

Servo myServo;
const int sensorPin = A0;
int value;
int angle;

void setup() {
  myServo.attach(9);
  Serial.begin(9600);
}

void loop() {
  value = analogRead(sensorPin);
  angle = map(value, 0, 1023, 0, 180);

  myServo.write(angle);

  Serial.print("Servo angle = ");
  Serial.println(angle);
  delay(100);
}
