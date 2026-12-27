const int buttonPin = 13;
const int ledPin = 2;
bool ledState = false;
bool lastState = HIGH;

void setup() {
  pinMode(buttonPin, INPUT_PULLUP);
  pinMode(ledPin, OUTPUT);
}

void loop() {
  bool currentState = digitalRead(buttonPin);
  if (lastState == HIGH && currentState == LOW) {
    ledState = !ledState;
    digitalWrite(ledPin, ledState ? HIGH : LOW);
    delay(200);
  }
  lastState = currentState;
}
