String command;

void setup() {
  pinMode(8, OUTPUT);
  Serial.begin(9600);
  Serial.println("Send LED:ON or LED:OFF");
}

void loop() {
  if (Serial.available() > 0) {
    command = Serial.readStringUntil('\n');
    command.trim();

    if (command == "LED:ON") {
      digitalWrite(8, HIGH);
      Serial.println("LED switched ON");
    }

    if (command == "LED:OFF") {
      digitalWrite(8, LOW);
      Serial.println("LED switched OFF");
    }
  }
}
