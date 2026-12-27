const int pirPin = 8;
const int ledPin = 10;
const int buzzerPin = 9;

void setup() {
  pinMode(pirPin, INPUT);
  pinMode(ledPin, OUTPUT);
  pinMode(buzzerPin, OUTPUT);
}

void loop() {
  if (digitalRead(pirPin) == HIGH) {
    digitalWrite(ledPin, HIGH);
    tone(buzzerPin, 900, 200);
    delay(250);
  } else {
    digitalWrite(ledPin, LOW);
    noTone(buzzerPin);
  }
}
