const int sensorPin = A0;
int value1;
int value2;
int value3;
int value4;
int averageValue;

void setup() {
  Serial.begin(9600);
}

void loop() {
  value1 = analogRead(sensorPin);
  value2 = analogRead(sensorPin);
  value3 = analogRead(sensorPin);
  value4 = analogRead(sensorPin);

  averageValue = (value1 + value2 + value3 + value4) / 4;

  Serial.print("Average of 4 = ");
  Serial.println(averageValue);
  delay(500);
}
