const int buttonA = 13;
const int buttonB = 14;
const int ledA = 2;
const int ledB = 4;

void setup() {
  pinMode(buttonA, INPUT_PULLUP);
  pinMode(buttonB, INPUT_PULLUP);
  pinMode(ledA, OUTPUT);
  pinMode(ledB, OUTPUT);
}

void loop() {
  digitalWrite(ledA, digitalRead(buttonA) == LOW ? HIGH : LOW);
  digitalWrite(ledB, digitalRead(buttonB) == LOW ? HIGH : LOW);
}
