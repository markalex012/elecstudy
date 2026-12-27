#include <Servo.h>

Servo myServo;
String command;

void setup() {
  pinMode(8, OUTPUT);
  pinMode(9, OUTPUT);
  pinMode(10, OUTPUT);
  myServo.attach(11);
  Serial.begin(9600);
  Serial.println("Commands:");
  Serial.println("RED, GREEN, BLUE, OFF, OPEN, MID, CLOSE");
}

void loop() {
  if (Serial.available() > 0) {
    command = Serial.readStringUntil('\n');
    command.trim();

    if (command == "RED") {
      digitalWrite(8, HIGH);
      digitalWrite(9, LOW);
      digitalWrite(10, LOW);
      Serial.println("Red output");
    }

    if (command == "GREEN") {
      digitalWrite(8, LOW);
      digitalWrite(9, HIGH);
      digitalWrite(10, LOW);
      Serial.println("Green output");
    }

    if (command == "BLUE") {
      digitalWrite(8, LOW);
      digitalWrite(9, LOW);
      digitalWrite(10, HIGH);
      Serial.println("Blue output");
    }

    if (command == "OFF") {
      digitalWrite(8, LOW);
      digitalWrite(9, LOW);
      digitalWrite(10, LOW);
      Serial.println("All outputs off");
    }

    if (command == "OPEN") {
      myServo.write(180);
      Serial.println("Servo open");
    }

    if (command == "MID") {
      myServo.write(90);
      Serial.println("Servo middle");
    }

    if (command == "CLOSE") {
      myServo.write(0);
      Serial.println("Servo close");
    }
  }
}
