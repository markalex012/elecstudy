#include <Servo.h>

Servo myServo;
String command;
int angle = 90;

void setup() {
  myServo.attach(9);
  Serial.begin(9600);
  Serial.println("Send SERVO:number for example SERVO:45");
}

void loop() {
  if (Serial.available() > 0) {
    command = Serial.readStringUntil('\n');
    command.trim();

    if (command.startsWith("SERVO:")) {
      angle = command.substring(6).toInt();

      if (angle < 0) {
        angle = 0;
      }

      if (angle > 180) {
        angle = 180;
      }

      myServo.write(angle);
      Serial.print("Servo set to ");
      Serial.println(angle);
    }
  }
}
