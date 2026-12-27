const int ledPin = 9;

void setup() {
  pinMode(ledPin, OUTPUT);
}

void loop() {
  analogWrite(ledPin, 0);
  delay(700);
  analogWrite(ledPin, 64);
  delay(700);
  analogWrite(ledPin, 128);
  delay(700);
  analogWrite(ledPin, 255);
  delay(700);
}
