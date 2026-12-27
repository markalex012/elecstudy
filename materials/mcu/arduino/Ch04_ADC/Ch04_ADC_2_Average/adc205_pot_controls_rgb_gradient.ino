const int sensorPin = A0;
const int redPin = 9;
const int greenPin = 10;
const int bluePin = 11;
int value;
int redValue;
int greenValue;
int blueValue;

void setup() {
  pinMode(redPin, OUTPUT);
  pinMode(greenPin, OUTPUT);
  pinMode(bluePin, OUTPUT);
  Serial.begin(9600);
}

void loop() {
  value = analogRead(sensorPin);
  redValue = map(value, 0, 1023, 255, 0);
  greenValue = map(value, 0, 1023, 0, 255);
  blueValue = map(value, 0, 1023, 50, 200);

  analogWrite(redPin, redValue);
  analogWrite(greenPin, greenValue);
  analogWrite(bluePin, blueValue);

  Serial.print("R=");
  Serial.print(redValue);
  Serial.print(" G=");
  Serial.print(greenValue);
  Serial.print(" B=");
  Serial.println(blueValue);
  delay(100);
}
