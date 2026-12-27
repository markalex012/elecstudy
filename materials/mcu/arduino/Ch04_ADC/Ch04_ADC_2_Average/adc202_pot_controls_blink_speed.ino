const int sensorPin = A0;
const int ledPin = 8;
int value;
int delayTime;

void setup() {
  pinMode(ledPin, OUTPUT);
  Serial.begin(9600);
}

void loop() {
  value = analogRead(sensorPin);
  delayTime = map(value, 0, 1023, 50, 1000);

  Serial.print("Blink delay = ");
  Serial.println(delayTime);

  digitalWrite(ledPin, HIGH);
  delay(delayTime);
  digitalWrite(ledPin, LOW);
  delay(delayTime);
}
