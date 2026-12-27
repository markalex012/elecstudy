char command;

void setup() {
  Serial.begin(9600);
  Serial.println("Half duplex command menu");
  Serial.println("a - hello");
  Serial.println("b - show board");
  Serial.println("c - show year");
}

void loop() {
  if (Serial.available() > 0) {
    command = Serial.read();

    if (command == 'a') {
      Serial.println("Hello, student!");
    }

    if (command == 'b') {
      Serial.println("Board: Arduino Uno");
    }

    if (command == 'c') {
      Serial.println("Year: 2026");
    }
  }
}
