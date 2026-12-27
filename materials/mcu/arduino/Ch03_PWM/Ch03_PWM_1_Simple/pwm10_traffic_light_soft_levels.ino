const int redLed = 9;
const int yellowLed = 10;
const int greenLed = 11;

void setup() {
  pinMode(redLed, OUTPUT);
  pinMode(yellowLed, OUTPUT);
  pinMode(greenLed, OUTPUT);
}

void loop() {
  analogWrite(redLed, 255);
  analogWrite(yellowLed, 0);
  analogWrite(greenLed, 0);
  delay(1500);

  analogWrite(redLed, 80);
  analogWrite(yellowLed, 255);
  analogWrite(greenLed, 0);
  delay(1200);

  analogWrite(redLed, 0);
  analogWrite(yellowLed, 0);
  analogWrite(greenLed, 255);
  delay(1500);
}
