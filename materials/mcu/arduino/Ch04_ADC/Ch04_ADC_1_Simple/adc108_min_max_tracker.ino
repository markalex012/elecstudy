const int sensorPin = A0;
int value;
int minValue = 1023;
int maxValue = 0;

void setup() {
  Serial.begin(9600);
}

void loop() {
  value = analogRead(sensorPin);

  if (value < minValue) {
    minValue = value;
  }

  if (value > maxValue) {
    maxValue = value;
  }

  Serial.print("Now = ");
  Serial.print(value);
  Serial.print("  Min = ");
  Serial.print(minValue);
  Serial.print("  Max = ");
  Serial.println(maxValue);
  delay(400);
}
