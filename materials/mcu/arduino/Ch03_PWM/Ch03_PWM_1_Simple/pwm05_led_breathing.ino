const int ledPin = 9;
int brightness = 0;
int stepValue = 5;

void setup() {
  pinMode(ledPin, OUTPUT);
}

void loop() {
  analogWrite(ledPin, brightness);
  delay(25);

  brightness = brightness + stepValue;

  if (brightness >= 255 || brightness <= 0) {
    stepValue = -stepValue;
  }
}
