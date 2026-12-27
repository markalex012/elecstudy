#include <ESP32Servo.h>
Servo myServo;

void setup() {
  Serial.begin(115200);
  myServo.attach(26);
  Serial.println("Use SERVO:number");
}

void loop() {
  if (Serial.available()) {
    String cmd = Serial.readStringUntil('\n');
    cmd.trim();
    if (cmd.startsWith("SERVO:")) {
      int angleValue = constrain(cmd.substring(6).toInt(), 0, 180);
      myServo.write(angleValue);
    }
  }
}
