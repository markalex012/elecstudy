const int sensorPin = A0;
long sum = 0;
int averageValue;
int i;

void setup() {
  Serial.begin(9600);
}

void loop() {
  sum = 0;

  for (i = 0; i < 10; i++) {
    sum = sum + analogRead(sensorPin);
    delay(10);
  }

  averageValue = sum / 10;

  Serial.print("Average of 10 = ");
  Serial.println(averageValue);
  delay(500);
}
