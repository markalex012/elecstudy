const int buttonPin = 13;
const int ledPin = 2;
int delayTime = 200;
bool lastState = HIGH;

void setup() {
  pinMode(buttonPin, INPUT_PULLUP);
  pinMode(ledPin, OUTPUT);
}

void loop() {
  bool currentState = digitalRead(buttonPin);
  if (lastState == HIGH && currentState == LOW) {
    delayTime += 200;
    if (delayTime > 1000) {
      delayTime = 200;
    }
    delay(200);
  }
  lastState = currentState;

  digitalWrite(ledPin, HIGH);
  delay(delayTime);
  digitalWrite(ledPin, LOW);
  delay(delayTime);
}
