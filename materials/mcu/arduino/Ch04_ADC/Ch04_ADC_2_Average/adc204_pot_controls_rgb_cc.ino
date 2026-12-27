const int sensorPin = A0;
const int redPin = 9;
const int greenPin = 10;
const int bluePin = 11;
int value;

void setup() {
  pinMode(redPin, OUTPUT);
  pinMode(greenPin, OUTPUT);
  pinMode(bluePin, OUTPUT);
  Serial.begin(9600);
}

void loop() {
  value = analogRead(sensorPin);

  if (value < 341) {
    analogWrite(redPin, 255);
    analogWrite(greenPin, 0);
    analogWrite(bluePin, 0);
    Serial.println("Color = RED");
  }

  if (value >= 341 && value < 682) {
    analogWrite(redPin, 0);
    analogWrite(greenPin, 255);
    analogWrite(bluePin, 0);
    Serial.println("Color = GREEN");
  }

  if (value >= 682) {
    analogWrite(redPin, 0);
    analogWrite(greenPin, 0);
    analogWrite(bluePin, 255);
    Serial.println("Color = BLUE");
  }

  delay(200);
}
