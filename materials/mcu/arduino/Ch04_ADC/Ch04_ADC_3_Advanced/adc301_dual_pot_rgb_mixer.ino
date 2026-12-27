const int sensorRed = A0;
const int sensorGreen = A1;
const int redPin = 9;
const int greenPin = 10;
const int bluePin = 11;
int redValue;
int greenValue;

void setup() {
  pinMode(redPin, OUTPUT);
  pinMode(greenPin, OUTPUT);
  pinMode(bluePin, OUTPUT);
  Serial.begin(9600);
}

void loop() {
  redValue = map(analogRead(sensorRed), 0, 1023, 0, 255);
  greenValue = map(analogRead(sensorGreen), 0, 1023, 0, 255);

  analogWrite(redPin, redValue);
  analogWrite(greenPin, greenValue);
  analogWrite(bluePin, 255 - ((redValue + greenValue) / 2));

  Serial.print("R=");
  Serial.print(redValue);
  Serial.print(" G=");
  Serial.print(greenValue);
  Serial.print(" B=");
  Serial.println(255 - ((redValue + greenValue) / 2));
  delay(100);
}
