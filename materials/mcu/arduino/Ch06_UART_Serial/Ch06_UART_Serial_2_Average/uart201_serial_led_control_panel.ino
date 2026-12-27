char command;

void setup() {
  pinMode(8, OUTPUT);
  pinMode(9, OUTPUT);
  pinMode(10, OUTPUT);
  Serial.begin(9600);
  Serial.println("Serial LED control panel");
  Serial.println("r - red LED, g - green LED, b - blue LED, x - all off");
}

void loop() {
  if (Serial.available() > 0) {
    command = Serial.read();

    if (command == 'r') {
      digitalWrite(8, HIGH);
      digitalWrite(9, LOW);
      digitalWrite(10, LOW);
      Serial.println("Red LED ON");
    }

    if (command == 'g') {
      digitalWrite(8, LOW);
      digitalWrite(9, HIGH);
      digitalWrite(10, LOW);
      Serial.println("Green LED ON");
    }

    if (command == 'b') {
      digitalWrite(8, LOW);
      digitalWrite(9, LOW);
      digitalWrite(10, HIGH);
      Serial.println("Blue LED ON");
    }

    if (command == 'x') {
      digitalWrite(8, LOW);
      digitalWrite(9, LOW);
      digitalWrite(10, LOW);
      Serial.println("All LEDs OFF");
    }
  }
}
