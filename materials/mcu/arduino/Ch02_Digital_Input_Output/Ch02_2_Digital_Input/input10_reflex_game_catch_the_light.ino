const int buttonPin = 2;
const int led1 = 8;
const int led2 = 9;
const int led3 = 10;
const int led4 = 11;

void setup() {
  pinMode(buttonPin, INPUT_PULLUP);
  pinMode(led1, OUTPUT);
  pinMode(led2, OUTPUT);
  pinMode(led3, OUTPUT);
  pinMode(led4, OUTPUT);
}

void loop() {
  digitalWrite(led1, HIGH); digitalWrite(led2, LOW);  digitalWrite(led3, LOW);  digitalWrite(led4, LOW);  delay(120);
  if (digitalRead(buttonPin) == LOW) { flashResult(led1); }

  digitalWrite(led1, LOW);  digitalWrite(led2, HIGH); digitalWrite(led3, LOW);  digitalWrite(led4, LOW);  delay(120);
  if (digitalRead(buttonPin) == LOW) { flashResult(led2); }

  digitalWrite(led1, LOW);  digitalWrite(led2, LOW);  digitalWrite(led3, HIGH); digitalWrite(led4, LOW);  delay(120);
  if (digitalRead(buttonPin) == LOW) { flashResult(led3); }

  digitalWrite(led1, LOW);  digitalWrite(led2, LOW);  digitalWrite(led3, LOW);  digitalWrite(led4, HIGH); delay(120);
  if (digitalRead(buttonPin) == LOW) { flashResult(led4); }
}

void flashResult(int winnerLed) {
  digitalWrite(led1, LOW);
  digitalWrite(led2, LOW);
  digitalWrite(led3, LOW);
  digitalWrite(led4, LOW);

  digitalWrite(winnerLed, HIGH);
  delay(1000);
  digitalWrite(winnerLed, LOW);
}
