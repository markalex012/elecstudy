char command;

void setup() {
  pinMode(LED_BUILTIN, OUTPUT);
  Serial.begin(9600);

  Serial.println("Simple Arduino Menu");
  Serial.println("a - say hello");
  Serial.println("b - blink LED three times");
  Serial.println("c - show a fun fact");
}

void loop() {
  if (Serial.available() > 0) {
    command = Serial.read();

    if (command == 'a') {
      Serial.println("Hello, student!");
    }

    if (command == 'b') {
      Serial.println("Blinking LED...");

      digitalWrite(LED_BUILTIN, HIGH);
      delay(300);
      digitalWrite(LED_BUILTIN, LOW);
      delay(300);

      digitalWrite(LED_BUILTIN, HIGH);
      delay(300);
      digitalWrite(LED_BUILTIN, LOW);
      delay(300);

      digitalWrite(LED_BUILTIN, HIGH);
      delay(300);
      digitalWrite(LED_BUILTIN, LOW);
      delay(300);

      Serial.println("Done.");
    }

    if (command == 'c') {
      Serial.println("Fun fact: Arduino Uno uses the ATmega328P chip.");
    }
  }
}
