char command;
unsigned long lastTime = 0;
int ledState = LOW;

void setup() {
  pinMode(LED_BUILTIN, OUTPUT);
  Serial.begin(9600);
  Serial.println("Full duplex: Arduino sends heartbeat and receives commands.");
  Serial.println("Type 1 to turn LED on, 0 to turn LED off.");
}

void loop() {
  if (millis() - lastTime >= 1000) {
    Serial.println("Heartbeat...");
    lastTime = millis();
  }

  if (Serial.available() > 0) {
    command = Serial.read();

    if (command == '1') {
      ledState = HIGH;
      digitalWrite(LED_BUILTIN, ledState);
      Serial.println("LED ON");
    }

    if (command == '0') {
      ledState = LOW;
      digitalWrite(LED_BUILTIN, ledState);
      Serial.println("LED OFF");
    }
  }
}
