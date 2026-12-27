const int buttonPin = 2;
const int ledPin = 8;

void setup() {
  pinMode(buttonPin, INPUT_PULLUP);
  pinMode(ledPin, OUTPUT);
}

void loop() {
  digitalWrite(ledPin, LOW);

  while (digitalRead(buttonPin) == HIGH) {
  }

  delay(1000);
  digitalWrite(ledPin, HIGH);
  delay(150);
  digitalWrite(ledPin, LOW);

  while (digitalRead(buttonPin) == LOW) {
  }
}
