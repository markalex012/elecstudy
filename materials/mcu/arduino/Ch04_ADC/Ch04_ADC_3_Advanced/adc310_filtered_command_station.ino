const int sensorPin = A0;
const int ledPin = 9;
const int buzzerPin = 8;
int values[10];
int i;
int j;
int temp;
long sum;
int filteredAverage;
char command = 'l';

void setup() {
  pinMode(ledPin, OUTPUT);
  pinMode(buzzerPin, OUTPUT);
  Serial.begin(9600);
  Serial.println("Send l for LED mode or b for buzzer mode.");
}

void loop() {
  if (Serial.available() > 0) {
    command = Serial.read();
  }

  for (i = 0; i < 10; i++) {
    values[i] = analogRead(sensorPin);
    delay(4);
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

  if (command == 'l') {
    analogWrite(ledPin, map(filteredAverage, 0, 1023, 0, 255));
    noTone(buzzerPin);
    Serial.print("LED mode, filtered=");
    Serial.println(filteredAverage);
  }

  if (command == 'b') {
    tone(buzzerPin, map(filteredAverage, 0, 1023, 300, 1800));
    analogWrite(ledPin, 0);
    Serial.print("Buzzer mode, filtered=");
    Serial.println(filteredAverage);
  }

  delay(120);
}
