#include <ESP32Servo.h>
Servo myServo;

void setup() {
  Serial.begin(115200);
  myServo.attach(26);
  Serial.println("Send angle 0..180");
}

void loop() {
  if (Serial.available()) {
    int angleValue = constrain(Serial.parseInt(), 0, 180);
    myServo.write(angleValue);
    Serial.println(angleValue);
  }
}
