char command;
int speedValue = 0;

void setup() {
  pinMode(9, OUTPUT);
  pinMode(8, OUTPUT);
  pinMode(7, OUTPUT);
  digitalWrite(8, HIGH);
  digitalWrite(7, LOW);
  Serial.begin(9600);
  Serial.println("Motor serial commands: a=slow, b=medium, c=fast, s=stop");
}

void loop() {
  if (Serial.available() > 0) {
    command = Serial.read();

    if (command == 'a') {
      speedValue = 80;
    }

    if (command == 'b') {
      speedValue = 160;
    }

    if (command == 'c') {
      speedValue = 255;
    }

    if (command == 's') {
      speedValue = 0;
    }

    analogWrite(9, speedValue);
    Serial.print("Motor speed = ");
    Serial.println(speedValue);
  }
}
