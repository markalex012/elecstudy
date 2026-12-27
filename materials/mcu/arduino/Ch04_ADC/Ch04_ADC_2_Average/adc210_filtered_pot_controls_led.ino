const int sensorPin = A0;
const int ledPin = 9;
int values[10];
int i;
int j;
int temp;
long sum;
int filteredAverage;
int pwmValue;

void setup() {
  pinMode(ledPin, OUTPUT);
  Serial.begin(9600);
}

void loop() {
  for (i = 0; i < 10; i++) {
    values[i] = analogRead(sensorPin);
    delay(5);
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
  pwmValue = map(filteredAverage, 0, 1023, 0, 255);

  analogWrite(ledPin, pwmValue);

  Serial.print("Filtered ADC = ");
  Serial.print(filteredAverage);
  Serial.print("  PWM = ");
  Serial.println(pwmValue);
  delay(100);
}
