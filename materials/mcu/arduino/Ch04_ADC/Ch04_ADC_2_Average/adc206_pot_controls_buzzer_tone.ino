const int sensorPin = A0;
const int buzzerPin = 8;
int value;
int frequency;

void setup() {
  pinMode(buzzerPin, OUTPUT);
  Serial.begin(9600);
}

void loop() {
  value = analogRead(sensorPin);
  frequency = map(value, 0, 1023, 200, 2000);

  tone(buzzerPin, frequency);

  Serial.print("Frequency = ");
  Serial.println(frequency);
  delay(100);
}
