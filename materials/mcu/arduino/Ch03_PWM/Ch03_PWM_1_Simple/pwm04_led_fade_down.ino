const int ledPin = 9;
int brightness = 255;

void setup() {
  pinMode(ledPin, OUTPUT);
}

void loop() {
  analogWrite(ledPin, brightness);
  delay(20);

  brightness = brightness - 5;
  if (brightness < 0) {
    brightness = 255;
  }
}
