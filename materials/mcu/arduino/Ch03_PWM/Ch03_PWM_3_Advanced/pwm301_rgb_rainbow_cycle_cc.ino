const int redPin = 9;
const int greenPin = 10;
const int bluePin = 11;
int value;

void setup() {
  pinMode(redPin, OUTPUT);
  pinMode(greenPin, OUTPUT);
  pinMode(bluePin, OUTPUT);
}

void loop() {
  for (value = 0; value <= 255; value = value + 5) {
    analogWrite(redPin, 255 - value);
    analogWrite(greenPin, value);
    analogWrite(bluePin, 0);
    delay(15);
  }

  for (value = 0; value <= 255; value = value + 5) {
    analogWrite(redPin, 0);
    analogWrite(greenPin, 255 - value);
    analogWrite(bluePin, value);
    delay(15);
  }

  for (value = 0; value <= 255; value = value + 5) {
    analogWrite(redPin, value);
    analogWrite(greenPin, 0);
    analogWrite(bluePin, 255 - value);
    delay(15);
  }
}
