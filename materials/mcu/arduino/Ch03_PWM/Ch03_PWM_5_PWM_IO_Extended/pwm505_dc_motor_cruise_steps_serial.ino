const int enA = 9;
const int in1 = 8;
const int in2 = 7;
const int nextButton = 4;
int stepIndex = 0;
int lastButton = HIGH;
int speeds[5] = {0, 60, 120, 180, 255};

void setup() {
  pinMode(enA, OUTPUT);
  pinMode(in1, OUTPUT);
  pinMode(in2, OUTPUT);
  pinMode(nextButton, INPUT_PULLUP);
  digitalWrite(in1, HIGH);
  digitalWrite(in2, LOW);
  Serial.begin(9600);
  Serial.println("Press button to move through 5 cruise speed steps.");
}

void loop() {
  if (digitalRead(nextButton) == LOW && lastButton == HIGH) {
    stepIndex = stepIndex + 1;
    if (stepIndex > 4) {
      stepIndex = 0;
    }

    analogWrite(enA, speeds[stepIndex]);
    Serial.print("Cruise step speed = ");
    Serial.println(speeds[stepIndex]);
    delay(200);
  }

  lastButton = digitalRead(nextButton);
}
