const int sensorPin = A0;
int values[10];
int i;
int j;
int temp;
long sum = 0;
int filteredAverage;

void setup() {
  Serial.begin(9600);
}

void loop() {
  for (i = 0; i < 10; i++) {
    values[i] = analogRead(sensorPin);
    delay(10);
  }

  for (i = 0; i < 9; i++) {
    for (j = i + 1; j < 10; j++) {
      if (values[j] < values[i]) {
        temp = values[i];
        values[i] = values[j];
        values[j] = temp;
      }
    }
  }

  sum = 0;
  for (i = 1; i < 9; i++) {
    sum = sum + values[i];
  }

  filteredAverage = sum / 8;

  Serial.print("10 samples, drop 2 extremes, avg = ");
  Serial.println(filteredAverage);
  delay(500);
}
