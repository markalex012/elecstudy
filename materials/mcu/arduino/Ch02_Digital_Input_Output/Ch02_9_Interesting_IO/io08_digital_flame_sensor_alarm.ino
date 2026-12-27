const int flamePin = 8;
const int redLed = 10;
const int buzzerPin = 9;

void setup() {
  pinMode(flamePin, INPUT);
  pinMode(redLed, OUTPUT);
  pinMode(buzzerPin, OUTPUT);
}

void loop() {
  if (digitalRead(flamePin) == LOW) {
    digitalWrite(redLed, HIGH);
    tone(buzzerPin, 1500, 100);
    delay(120);
  } else {
    digitalWrite(redLed, LOW);
    noTone(buzzerPin);
    delay(100);
  }
}
