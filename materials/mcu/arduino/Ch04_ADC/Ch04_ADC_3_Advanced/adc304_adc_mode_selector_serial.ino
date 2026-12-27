const int sensorPin = A0;
int mode = 0;
char command;
int value;

void setup() {
  Serial.begin(9600);
  Serial.println("Send 0,1,2 to choose mode: RAW, VOLTAGE, PERCENT.");
}

void loop() {
  if (Serial.available() > 0) {
    command = Serial.read();

    if (command == '0') {
      mode = 0;
      Serial.println("Mode RAW");
    }

    if (command == '1') {
      mode = 1;
      Serial.println("Mode VOLTAGE");
    }

    if (command == '2') {
      mode = 2;
      Serial.println("Mode PERCENT");
    }
  }

  value = analogRead(sensorPin);

  if (mode == 0) {
    Serial.print("RAW = ");
    Serial.println(value);
  }

  if (mode == 1) {
    Serial.print("V = ");
    Serial.println(value * 5.0 / 1023.0, 2);
  }

  if (mode == 2) {
    Serial.print("% = ");
    Serial.println(map(value, 0, 1023, 0, 100));
  }

  delay(300);
}
