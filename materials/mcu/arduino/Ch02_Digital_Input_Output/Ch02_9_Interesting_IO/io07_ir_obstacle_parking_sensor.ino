const int irPin = 8;
const int greenLed = 10;
const int redLed = 11;
const int buzzerPin = 9;

void setup() {
  pinMode(irPin, INPUT);
  pinMode(greenLed, OUTPUT);
  pinMode(redLed, OUTPUT);
  pinMode(buzzerPin, OUTPUT);
}

void loop() {
  if (digitalRead(irPin) == LOW) {
    digitalWrite(greenLed, LOW);
    digitalWrite(redLed, HIGH);
    tone(buzzerPin, 1200, 100);
    delay(150);
  } else {
    digitalWrite(greenLed, HIGH);
    digitalWrite(redLed, LOW);
    noTone(buzzerPin);
    delay(100);
  }
}
