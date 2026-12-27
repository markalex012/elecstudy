#include <Servo.h>

Servo myServo;
const int modeButton = 4;
int mode = 0;
int lastButton = HIGH;
int angle = 0;
int stepValue = 3;

void setup() {
  myServo.attach(9);
  pinMode(modeButton, INPUT_PULLUP);
  Serial.begin(9600);
  Serial.println("Press button to change patrol speed: slow, medium, fast.");
}

void loop() {
  if (digitalRead(modeButton) == LOW && lastButton == HIGH) {
    mode = mode + 1;
    if (mode > 2) {
      mode = 0;
    }

    if (mode == 0) {
      Serial.println("Patrol speed: slow");
    }

    if (mode == 1) {
      Serial.println("Patrol speed: medium");
    }

    if (mode == 2) {
      Serial.println("Patrol speed: fast");
    }

    delay(200);
  }

  lastButton = digitalRead(modeButton);

  myServo.write(angle);

  if (mode == 0) {
    delay(70);
  }

  if (mode == 1) {
    delay(35);
  }

  if (mode == 2) {
    delay(15);
  }

  angle = angle + stepValue;

  if (angle >= 180 || angle <= 0) {
    stepValue = -stepValue;
  }
}
