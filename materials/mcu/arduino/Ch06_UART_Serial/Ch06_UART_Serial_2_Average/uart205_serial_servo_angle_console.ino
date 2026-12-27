#include <Servo.h>

Servo myServo;
String text;
int angle = 90;

void setup() {
  myServo.attach(9);
  Serial.begin(9600);
  Serial.println("Type a servo angle from 0 to 180.");
}

void loop() {
  if (Serial.available() > 0) {
    text = Serial.readStringUntil('\n');
    text.trim();
    angle = text.toInt();

    if (angle < 0) {
      angle = 0;
    }

    if (angle > 180) {
      angle = 180;
    }

    myServo.write(angle);
    Serial.print("Servo angle = ");
    Serial.println(angle);
  }
}
