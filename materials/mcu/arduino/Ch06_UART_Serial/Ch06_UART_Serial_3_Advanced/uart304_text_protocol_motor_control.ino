String command;
int speedValue = 0;

void setup() {
  pinMode(9, OUTPUT);
  pinMode(8, OUTPUT);
  pinMode(7, OUTPUT);
  digitalWrite(8, HIGH);
  digitalWrite(7, LOW);
  Serial.begin(9600);
  Serial.println("Commands: MOTOR:STOP MOTOR:LOW MOTOR:MID MOTOR:HIGH");
}

void loop() {
  if (Serial.available() > 0) {
    command = Serial.readStringUntil('\n');
    command.trim();

    if (command == "MOTOR:STOP") {
      speedValue = 0;
    }

    if (command == "MOTOR:LOW") {
      speedValue = 80;
    }

    if (command == "MOTOR:MID") {
      speedValue = 160;
    }

    if (command == "MOTOR:HIGH") {
      speedValue = 255;
    }

    analogWrite(9, speedValue);
    Serial.print("Motor speed = ");
    Serial.println(speedValue);
  }
}
