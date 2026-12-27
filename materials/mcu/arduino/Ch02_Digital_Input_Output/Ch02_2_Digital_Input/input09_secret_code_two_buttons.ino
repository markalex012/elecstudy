const int buttonA = 2;
const int buttonB = 3;
const int greenLed = 8;
const int redLed = 9;
int step = 0;

void setup() {
  pinMode(buttonA, INPUT_PULLUP);
  pinMode(buttonB, INPUT_PULLUP);
  pinMode(greenLed, OUTPUT);
  pinMode(redLed, OUTPUT);
}

void loop() {
  if (digitalRead(buttonA) == LOW) {
    if (step == 0 || step == 2) {
      step = step + 1;
    } else {
      step = 0;
      digitalWrite(redLed, HIGH);
      delay(300);
      digitalWrite(redLed, LOW);
    }
    delay(250);
  }

  if (digitalRead(buttonB) == LOW) {
    if (step == 1) {
      step = step + 1;
    } else {
      step = 0;
      digitalWrite(redLed, HIGH);
      delay(300);
      digitalWrite(redLed, LOW);
    }
    delay(250);
  }

  if (step == 3) {
    digitalWrite(greenLed, HIGH);
    delay(1000);
    digitalWrite(greenLed, LOW);
    step = 0;
  }
}
