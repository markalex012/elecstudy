const int redPin = 9;
const int greenPin = 10;
const int bluePin = 11;
int redValue;
int greenValue;

void setup() {
  pinMode(redPin, OUTPUT);
  pinMode(greenPin, OUTPUT);
  pinMode(bluePin, OUTPUT);
  randomSeed(analogRead(A0));
}

void loop() {
  redValue = random(180, 256);
  greenValue = random(40, 121);

  analogWrite(redPin, redValue);
  analogWrite(greenPin, greenValue);
  analogWrite(bluePin, 0);
  delay(random(40, 120));
}
