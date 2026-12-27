const int sensorPin = A0;
const int dirButton = 4;
const int enA = 9;
const int in1 = 8;
const int in2 = 7;
int direction = 0;
int lastButton = HIGH;
int speedValue;

void setup() {
  pinMode(dirButton, INPUT_PULLUP);
  pinMode(enA, OUTPUT);
  pinMode(in1, OUTPUT);
  pinMode(in2, OUTPUT);
  Serial.begin(9600);
  Serial.println("Potentiometer sets speed. Button changes motor direction.");
}

void loop() {
  if (digitalRead(dirButton) == LOW && lastButton == HIGH) {
    direction = !direction;
    if (direction == 0) {
      Serial.println("Direction = FORWARD");
    } else {
      Serial.println("Direction = BACKWARD");
    }
    delay(200);
  }

  lastButton = digitalRead(dirButton);

  if (direction == 0) {
    digitalWrite(in1, HIGH);
    digitalWrite(in2, LOW);
  } else {
    digitalWrite(in1, LOW);
    digitalWrite(in2, HIGH);
  }

  speedValue = map(analogRead(sensorPin), 0, 1023, 0, 255);
  analogWrite(enA, speedValue);

  Serial.print("Motor speed = ");
  Serial.println(speedValue);
  delay(150);
}
