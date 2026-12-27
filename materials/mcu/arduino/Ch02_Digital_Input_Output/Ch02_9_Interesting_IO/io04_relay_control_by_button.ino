const int relayPin = 8;
const int buttonPin = 9;
int relayState = LOW;
int buttonState;
int lastButtonState = HIGH;

void setup() {
  pinMode(relayPin, OUTPUT);
  pinMode(buttonPin, INPUT_PULLUP);
  digitalWrite(relayPin, relayState);
}

void loop() {
  buttonState = digitalRead(buttonPin);

  if (buttonState == LOW && lastButtonState == HIGH) {
    relayState = !relayState;
    digitalWrite(relayPin, relayState);
    delay(200);
  }

  lastButtonState = buttonState;
}
