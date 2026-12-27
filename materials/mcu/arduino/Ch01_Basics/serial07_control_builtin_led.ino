char command;

void setup() {
  pinMode(LED_BUILTIN, OUTPUT);
  Serial.begin(9600);
  Serial.println("Type 1 to turn LED on.");
  Serial.println("Type 0 to turn LED off.");
}

void loop() {
  if (Serial.available() > 0) {
    command = Serial.read();

    if (command == '1') {
      digitalWrite(LED_BUILTIN, HIGH);
      Serial.println("LED is ON");
    }

    if (command == '0') {
      digitalWrite(LED_BUILTIN, LOW);
      Serial.println("LED is OFF");
    }
  }
}
