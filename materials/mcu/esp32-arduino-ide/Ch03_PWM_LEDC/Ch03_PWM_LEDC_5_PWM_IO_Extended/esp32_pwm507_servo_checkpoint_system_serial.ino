#include <ESP32Servo.h>
Servo myServo;
const int saveButton = 13, playButton = 14;
int savedAngles[3] = {30, 90, 150};
int currentAngle = 0;
void setup() { Serial.begin(115200); pinMode(saveButton, INPUT_PULLUP); pinMode(playButton, INPUT_PULLUP); myServo.attach(26); }
void loop() {
  if (Serial.available()) { currentAngle = Serial.parseInt(); if (currentAngle < 0) currentAngle = 0; if (currentAngle > 180) currentAngle = 180; myServo.write(currentAngle); }
  if (digitalRead(saveButton) == LOW) { savedAngles[0] = currentAngle; savedAngles[1] = constrain(currentAngle + 30, 0, 180); savedAngles[2] = constrain(currentAngle + 60, 0, 180); delay(220); }
  if (digitalRead(playButton) == LOW) { for (int i = 0; i < 3; i++) { myServo.write(savedAngles[i]); delay(700); } }
}
