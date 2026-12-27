const int sensorPin = A0;
const int redPin = 9;
const int greenPin = 10;
const int bluePin = 11;
const int buzzerPin = 8;
int value;
int pwmValue;
int frequency;

void setup() {
  pinMode(redPin, OUTPUT);
  pinMode(greenPin, OUTPUT);
  pinMode(bluePin, OUTPUT);
  pinMode(buzzerPin, OUTPUT);
  Serial.begin(9600);
}

void loop() {
  value = analogRead(sensorPin);
  pwmValue = map(value, 0, 1023, 0, 255);
  frequency = map(value, 0, 1023, 300, 1500);

  analogWrite(redPin, pwmValue);
  analogWrite(greenPin, 255 - pwmValue);
  analogWrite(bluePin, pwmValue / 2);
  tone(buzzerPin, frequency);

  Serial.print("ADC=");
  Serial.print(value);
  Serial.print("  Tone=");
  Serial.println(frequency);
  delay(120);
}
