const int enA = 9;
const int in1 = 8;
const int in2 = 7;
const int forwardButton = 4;
const int backwardButton = 5;
const int stopButton = 6;

void setup() {
  pinMode(enA, OUTPUT);
  pinMode(in1, OUTPUT);
  pinMode(in2, OUTPUT);
  pinMode(forwardButton, INPUT_PULLUP);
  pinMode(backwardButton, INPUT_PULLUP);
  pinMode(stopButton, INPUT_PULLUP);
  analogWrite(enA, 180);
  Serial.begin(9600);
  Serial.println("Press FORWARD, BACKWARD or STOP buttons for the motor.");
}

void loop() {
  if (digitalRead(forwardButton) == LOW) {
    digitalWrite(in1, HIGH);
    digitalWrite(in2, LOW);
    Serial.println("Motor forward");
    delay(250);
  }

  if (digitalRead(backwardButton) == LOW) {
    digitalWrite(in1, LOW);
    digitalWrite(in2, HIGH);
    Serial.println("Motor backward");
    delay(250);
  }

  if (digitalRead(stopButton) == LOW) {
    analogWrite(enA, 0);
    Serial.println("Motor stopped");
    delay(250);
    analogWrite(enA, 180);
  }
}
