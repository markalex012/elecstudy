const int buttonPin = 2;
const int led1 = 8;
const int led2 = 9;
const int led3 = 10;
int buttonState;
int lastButtonState = HIGH;
int count = 0;

void setup() {
  pinMode(buttonPin, INPUT_PULLUP);
  pinMode(led1, OUTPUT);
  pinMode(led2, OUTPUT);
  pinMode(led3, OUTPUT);
}

void loop() {
  buttonState = digitalRead(buttonPin);

  if (buttonState == LOW && lastButtonState == HIGH) {
    count = count + 1;

    if (count > 3) {
      count = 0;
    }

    delay(200);
  }

  lastButtonState = buttonState;

  digitalWrite(led1, LOW);
  digitalWrite(led2, LOW);
  digitalWrite(led3, LOW);

  if (count == 1) {
    digitalWrite(led1, HIGH);
  }

  if (count == 2) {
    digitalWrite(led2, HIGH);
  }

  if (count == 3) {
    digitalWrite(led3, HIGH);
  }
}
