const int enA = 9;
const int in1 = 8;
const int in2 = 7;
const int modeButton = 4;
const int stopButton = 5;
int mode = 0;
int lastMode = HIGH;
int lastStop = HIGH;

void setup() {
  pinMode(enA, OUTPUT);
  pinMode(in1, OUTPUT);
  pinMode(in2, OUTPUT);
  pinMode(modeButton, INPUT_PULLUP);
  pinMode(stopButton, INPUT_PULLUP);
  digitalWrite(in1, HIGH);
  digitalWrite(in2, LOW);
  Serial.begin(9600);
  Serial.println("Mode button: ECO/TURBO. Stop button: pause motor.");
}

void loop() {
  if (digitalRead(modeButton) == LOW && lastMode == HIGH) {
    mode = !mode;

    if (mode == 0) {
      analogWrite(enA, 100);
      Serial.println("Motor mode: ECO");
    } else {
      analogWrite(enA, 230);
      Serial.println("Motor mode: TURBO");
    }

    delay(200);
  }

  if (digitalRead(stopButton) == LOW && lastStop == HIGH) {
    analogWrite(enA, 0);
    Serial.println("Motor paused for 2 seconds");
    delay(2000);

    if (mode == 0) {
      analogWrite(enA, 100);
    } else {
      analogWrite(enA, 230);
    }
  }

  lastMode = digitalRead(modeButton);
  lastStop = digitalRead(stopButton);
}
