const int enA = 9;
const int in1 = 8;
const int in2 = 7;
const int forwardButton = 4;
const int reverseButton = 5;
const int brakeButton = 6;

void setup() {
  pinMode(enA, OUTPUT);
  pinMode(in1, OUTPUT);
  pinMode(in2, OUTPUT);
  pinMode(forwardButton, INPUT_PULLUP);
  pinMode(reverseButton, INPUT_PULLUP);
  pinMode(brakeButton, INPUT_PULLUP);
  Serial.begin(9600);
  Serial.println("Forward, Reverse and Brake training mode.");
}

void loop() {
  if (digitalRead(forwardButton) == LOW) {
    digitalWrite(in1, HIGH);
    digitalWrite(in2, LOW);
    analogWrite(enA, 180);
    Serial.println("Forward drive");
    delay(250);
  }

  if (digitalRead(reverseButton) == LOW) {
    digitalWrite(in1, LOW);
    digitalWrite(in2, HIGH);
    analogWrite(enA, 180);
    Serial.println("Reverse drive");
    delay(250);
  }

  if (digitalRead(brakeButton) == LOW) {
    analogWrite(enA, 0);
    Serial.println("Brake applied");
    delay(250);
  }
}
