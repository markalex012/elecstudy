const int ledPin = 9;
int brightness = 0;

void setup() {
  pinMode(ledPin, OUTPUT);
}

void loop() {
  analogWrite(ledPin, brightness);
  delay(20);

  brightness = brightness + 5;
  if (brightness > 255) {
    brightness = 0;
  }
}
