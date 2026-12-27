const int buttonPin = 2;
volatile int mode = 0;

void setup() {
  pinMode(buttonPin, INPUT_PULLUP);
  Serial.begin(9600);
  attachInterrupt(digitalPinToInterrupt(buttonPin), nextMode, FALLING);
}

void loop() {
  if (mode == 0) {
    Serial.println("Mode 0: waiting");
  }

  if (mode == 1) {
    Serial.println("Mode 1: running");
  }

  if (mode == 2) {
    Serial.println("Mode 2: alarm");
  }

  delay(600);
}

void nextMode() {
  mode++;
  if (mode > 2) {
    mode = 0;
  }
}
