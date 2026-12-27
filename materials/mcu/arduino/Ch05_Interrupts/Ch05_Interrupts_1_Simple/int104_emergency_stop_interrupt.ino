const int stopButton = 2;
const int ledPin = 8;
volatile int stopped = 0;

void setup() {
  pinMode(stopButton, INPUT_PULLUP);
  pinMode(ledPin, OUTPUT);
  attachInterrupt(digitalPinToInterrupt(stopButton), emergencyStop, FALLING);
}

void loop() {
  if (stopped == 0) {
    digitalWrite(ledPin, HIGH);
    delay(200);
    digitalWrite(ledPin, LOW);
    delay(200);
  } else {
    digitalWrite(ledPin, LOW);
  }
}

void emergencyStop() {
  stopped = 1;
}
