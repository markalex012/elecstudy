#include <Servo.h>

Servo myServo;
const int startStopButton = 4;
int running = 0;
int lastButton = HIGH;
int angle = 0;
int stepValue = 5;

void setup() {
  myServo.attach(9);
  pinMode(startStopButton, INPUT_PULLUP);
  Serial.begin(9600);
  Serial.println("Press button to start or stop servo scanning.");
}

void loop() {
  if (digitalRead(startStopButton) == LOW && lastButton == HIGH) {
    running = !running;
    if (running == 1) {
      Serial.println("Scan started");
    } else {
      Serial.println("Scan stopped");
    }
    delay(200);
  }

  lastButton = digitalRead(startStopButton);

  if (running == 1) {
    myServo.write(angle);
    delay(60);
    angle = angle + stepValue;

    if (angle >= 180 || angle <= 0) {
      stepValue = -stepValue;
    }
  }
}
