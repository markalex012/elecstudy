#include <Servo.h>

Servo myServo;
char command;

void setup() {
  pinMode(8, OUTPUT);
  pinMode(9, OUTPUT);
  pinMode(10, OUTPUT);
  myServo.attach(11);
  Serial.begin(9600);
  Serial.println("IO station commands:");
  Serial.println("l = LED ON, x = LEDs OFF, s = servo 0, m = servo 90, h = servo 180");
}

void loop() {
  if (Serial.available() > 0) {
    command = Serial.read();

    if (command == 'l') {
      digitalWrite(8, HIGH);
      Serial.println("LED ON");
    }

    if (command == 'x') {
      digitalWrite(8, LOW);
      digitalWrite(9, LOW);
      digitalWrite(10, LOW);
      Serial.println("All outputs OFF");
    }

    if (command == 's') {
      myServo.write(0);
      Serial.println("Servo 0");
    }

    if (command == 'm') {
      myServo.write(90);
      Serial.println("Servo 90");
    }

    if (command == 'h') {
      myServo.write(180);
      Serial.println("Servo 180");
    }
  }
}
