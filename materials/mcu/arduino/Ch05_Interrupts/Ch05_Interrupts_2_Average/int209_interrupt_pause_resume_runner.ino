const int buttonPin = 2;
const int led1 = 8;
const int led2 = 9;
const int led3 = 10;
volatile int paused = 0;
int stepIndex = 0;

void setup() {
  pinMode(buttonPin, INPUT_PULLUP);
  pinMode(led1, OUTPUT);
  pinMode(led2, OUTPUT);
  pinMode(led3, OUTPUT);
  attachInterrupt(digitalPinToInterrupt(buttonPin), togglePause, FALLING);
}

void loop() {
  if (paused == 0) {
    digitalWrite(led1, stepIndex == 0);
    digitalWrite(led2, stepIndex == 1);
    digitalWrite(led3, stepIndex == 2);
    delay(200);

    stepIndex++;
    if (stepIndex > 2) {
      stepIndex = 0;
    }
  }
}

void togglePause() {
  paused = !paused;
}
