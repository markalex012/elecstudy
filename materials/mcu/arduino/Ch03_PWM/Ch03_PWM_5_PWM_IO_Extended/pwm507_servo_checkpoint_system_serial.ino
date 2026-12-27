#include <Servo.h>

Servo myServo;
const int nextButton = 4;
int checkpoint = 0;
int lastButton = HIGH;
int angles[5] = {0, 45, 90, 135, 180};

void setup() {
  myServo.attach(9);
  pinMode(nextButton, INPUT_PULLUP);
  Serial.begin(9600);
  Serial.println("Press button to move servo through checkpoints.");
}

void loop() {
  if (digitalRead(nextButton) == LOW && lastButton == HIGH) {
    checkpoint = checkpoint + 1;
    if (checkpoint > 4) {
      checkpoint = 0;
    }

    myServo.write(angles[checkpoint]);
    Serial.print("Checkpoint angle = ");
    Serial.println(angles[checkpoint]);
    delay(250);
  }

  lastButton = digitalRead(nextButton);
}
