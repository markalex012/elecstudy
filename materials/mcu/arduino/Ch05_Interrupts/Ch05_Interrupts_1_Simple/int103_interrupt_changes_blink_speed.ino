const int buttonPin = 2;
const int ledPin = 8;
volatile int mode = 0;
int delayTime = 800;

void setup() {
  pinMode(buttonPin, INPUT_PULLUP);
  pinMode(ledPin, OUTPUT);
  attachInterrupt(digitalPinToInterrupt(buttonPin), changeMode, FALLING);
}

void loop() {
  if (mode == 0) {
    delayTime = 800;
  }

  if (mode == 1) {
    delayTime = 300;
  }

  if (mode == 2) {
    delayTime = 100;
  }

  digitalWrite(ledPin, HIGH);
  delay(delayTime);
  digitalWrite(ledPin, LOW);
  delay(delayTime);
}

void changeMode() {
  mode++;
  if (mode > 2) {
    mode = 0;
  }
}
