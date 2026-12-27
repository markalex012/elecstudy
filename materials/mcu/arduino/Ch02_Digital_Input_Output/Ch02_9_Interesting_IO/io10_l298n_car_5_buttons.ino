const int in1 = 8;
const int in2 = 9;
const int in3 = 10;
const int in4 = 11;

const int buttonForward = 2;
const int buttonBackward = 3;
const int buttonStop = 4;
const int buttonLeft = 5;
const int buttonRight = 6;

void setup() {
  pinMode(in1, OUTPUT);
  pinMode(in2, OUTPUT);
  pinMode(in3, OUTPUT);
  pinMode(in4, OUTPUT);

  pinMode(buttonForward, INPUT_PULLUP);
  pinMode(buttonBackward, INPUT_PULLUP);
  pinMode(buttonStop, INPUT_PULLUP);
  pinMode(buttonLeft, INPUT_PULLUP);
  pinMode(buttonRight, INPUT_PULLUP);

  stopCar();
}

void loop() {
  if (digitalRead(buttonForward) == LOW) {
    moveForward();
  }

  if (digitalRead(buttonBackward) == LOW) {
    moveBackward();
  }

  if (digitalRead(buttonLeft) == LOW) {
    turnLeft();
  }

  if (digitalRead(buttonRight) == LOW) {
    turnRight();
  }

  if (digitalRead(buttonStop) == LOW) {
    stopCar();
  }
}

void moveForward() {
  digitalWrite(in1, HIGH);
  digitalWrite(in2, LOW);
  digitalWrite(in3, HIGH);
  digitalWrite(in4, LOW);
}

void moveBackward() {
  digitalWrite(in1, LOW);
  digitalWrite(in2, HIGH);
  digitalWrite(in3, LOW);
  digitalWrite(in4, HIGH);
}

void turnLeft() {
  digitalWrite(in1, LOW);
  digitalWrite(in2, LOW);
  digitalWrite(in3, HIGH);
  digitalWrite(in4, LOW);
}

void turnRight() {
  digitalWrite(in1, HIGH);
  digitalWrite(in2, LOW);
  digitalWrite(in3, LOW);
  digitalWrite(in4, LOW);
}

void stopCar() {
  digitalWrite(in1, LOW);
  digitalWrite(in2, LOW);
  digitalWrite(in3, LOW);
  digitalWrite(in4, LOW);
}
