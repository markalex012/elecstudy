const int sensorPin = A0;
int value;
int bars;
int i;

void setup() {
  Serial.begin(9600);
}

void loop() {
  value = analogRead(sensorPin);
  bars = map(value, 0, 1023, 0, 20);

  Serial.print("ADC = ");
  Serial.print(value);
  Serial.print("  ");

  for (i = 0; i < bars; i++) {
    Serial.print("#");
  }

  Serial.println();
  delay(400);
}
