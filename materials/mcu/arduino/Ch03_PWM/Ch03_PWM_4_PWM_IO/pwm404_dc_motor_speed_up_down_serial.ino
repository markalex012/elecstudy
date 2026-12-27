const int enA = 9;
const int in1 = 8;
const int in2 = 7;
const int upButton = 4;
const int downButton = 5;
int speedValue = 100;
int lastUp = HIGH;
int lastDown = HIGH;

void setup() {
  pinMode(enA, OUTPUT);
  pinMode(in1, OUTPUT);
  pinMode(in2, OUTPUT);
  pinMode(upButton, INPUT_PULLUP);
  pinMode(downButton, INPUT_PULLUP);
  digitalWrite(in1, HIGH);
  digitalWrite(in2, LOW);
  Serial.begin(9600);
  Serial.println("Motor forward. UP increases speed, DOWN decreases speed.");
}

void loop() {
  if (digitalRead(upButton) == LOW && lastUp == HIGH) {
    speedValue = speedValue + 25;
    if (speedValue > 255) {
      speedValue = 255;
    }
    Serial.print("Motor speed = ");
    Serial.println(speedValue);
    delay(200);
  }

  if (digitalRead(downButton) == LOW && lastDown == HIGH) {
    speedValue = speedValue - 25;
    if (speedValue < 0) {
      speedValue = 0;
    }
    Serial.print("Motor speed = ");
    Serial.println(speedValue);
    delay(200);
  }

  lastUp = digitalRead(upButton);
  lastDown = digitalRead(downButton);

  analogWrite(enA, speedValue);
}
