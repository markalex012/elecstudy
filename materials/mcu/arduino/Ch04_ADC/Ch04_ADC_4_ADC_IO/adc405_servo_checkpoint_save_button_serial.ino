#include <Servo.h>

Servo myServo;
const int sensorPin = A0;
const int saveButton = 4;
int savedAngle = 90;
int angle;
int lastButton = HIGH;

void setup() {
  myServo.attach(9);
  pinMode(saveButton, INPUT_PULLUP);
  Serial.begin(9600);
  Serial.println("Turn potentiometer to angle and press button to save checkpoint.");
}

void loop() {
  angle = map(analogRead(sensorPin), 0, 1023, 0, 180);
  myServo.write(angle);

  if (digitalRead(saveButton) == LOW && lastButton == HIGH) {
    savedAngle = angle;
    Serial.print("Saved checkpoint angle = ");
    Serial.println(savedAngle);
    delay(200);
  }

  lastButton = digitalRead(saveButton);
}
