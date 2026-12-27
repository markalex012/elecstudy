const int sensorPin = A0;
int value;
int minValue;
int maxValue;
long sum;
int filteredAverage;
int i;

void setup() {
  Serial.begin(9600);
}

void loop() {
  minValue = 1023;
  maxValue = 0;
  sum = 0;

  for (i = 0; i < 10; i++) {
    value = analogRead(sensorPin);
    sum = sum + value;

    if (value < minValue) {
      minValue = value;
    }

    if (value > maxValue) {
      maxValue = value;
    }

    delay(10);
  }

  filteredAverage = (sum - minValue - maxValue) / 8;

  Serial.print("Filtered avg = ");
  Serial.println(filteredAverage);
  delay(500);
}
