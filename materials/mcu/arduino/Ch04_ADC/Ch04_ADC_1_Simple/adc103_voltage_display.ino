const int sensorPin = A0;
int value;
float voltage;

void setup() {
  Serial.begin(9600);
}

void loop() {
  value = analogRead(sensorPin);
  voltage = value * 5.0 / 1023.0;

  Serial.print("Voltage = ");
  Serial.print(voltage, 2);
  Serial.println(" V");
  delay(500);
}
