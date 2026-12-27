const int buttonPin = 8;
const int buzzerPin = 9;

void setup() {
  pinMode(buttonPin, INPUT_PULLUP);
  pinMode(buzzerPin, OUTPUT);
}

void loop() {
  if (digitalRead(buttonPin) == LOW) {
    tone(buzzerPin, 523, 150);
    delay(200);
    tone(buzzerPin, 659, 150);
    delay(200);
    tone(buzzerPin, 784, 200);
    delay(300);
  }
}
