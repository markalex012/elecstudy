const int redPin = 9;
const int greenPin = 10;
const int bluePin = 11;

void setup() {
  pinMode(redPin, OUTPUT);
  pinMode(greenPin, OUTPUT);
  pinMode(bluePin, OUTPUT);
}

void loop() {
  analogWrite(redPin, 100);
  analogWrite(greenPin, 255);
  analogWrite(bluePin, 255);
  delay(1000);

  analogWrite(redPin, 255);
  analogWrite(greenPin, 100);
  analogWrite(bluePin, 255);
  delay(1000);

  analogWrite(redPin, 255);
  analogWrite(greenPin, 255);
  analogWrite(bluePin, 100);
  delay(1000);

  analogWrite(redPin, 180);
  analogWrite(greenPin, 180);
  analogWrite(bluePin, 255);
  delay(1000);
}
