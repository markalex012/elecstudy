const int sensor1 = A0;
const int sensor2 = A1;
const int led1 = 8;
const int led2 = 9;
int value1;
int value2;

int filteredRead(int pin) {
  int values[5];
  int i;
  int j;
  int temp;
  int sum = 0;

  for (i = 0; i < 5; i++) {
    values[i] = analogRead(pin);
    delay(3);
  }

  for (i = 0; i < 4; i++) {
    for (j = i + 1; j < 5; j++) {
      if (values[j] < values[i]) {
        temp = values[i];
        values[i] = values[j];
        values[j] = temp;
      }
    }
  }

  for (i = 1; i < 4; i++) {
    sum = sum + values[i];
  }

  return sum / 3;
}

void setup() {
  pinMode(led1, OUTPUT);
  pinMode(led2, OUTPUT);
  Serial.begin(9600);
}

void loop() {
  value1 = filteredRead(sensor1);
  value2 = filteredRead(sensor2);

  if (value1 > value2) {
    digitalWrite(led1, HIGH);
    digitalWrite(led2, LOW);
  } else {
    digitalWrite(led1, LOW);
    digitalWrite(led2, HIGH);
  }

  Serial.print("Filtered A0=");
  Serial.print(value1);
  Serial.print("  Filtered A1=");
  Serial.println(value2);
  delay(120);
}
