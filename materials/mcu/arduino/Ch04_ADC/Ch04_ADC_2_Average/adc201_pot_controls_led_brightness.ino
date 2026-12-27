const int sensorPin = A0;
const int ledPin = 9;
int value;
int pwmValue;

void setup() {
  pinMode(ledPin, OUTPUT);
  Serial.begin(9600);
}

void loop() {
  value = analogRead(sensorPin);
  pwmValue = map(value, 0, 1023, 0, 255);

  analogWrite(ledPin, pwmValue);

  Serial.print("ADC = ");
  Serial.print(value);
  Serial.print("  PWM = ");
  Serial.println(pwmValue);
  delay(100);
}
