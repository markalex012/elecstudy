const int enA = 9;
const int in1 = 8;
const int in2 = 7;
const int modeButton = 4;
int mode = 0;
int lastModeButton = HIGH;

void setup() {
  pinMode(enA, OUTPUT);
  pinMode(in1, OUTPUT);
  pinMode(in2, OUTPUT);
  pinMode(modeButton, INPUT_PULLUP);
  digitalWrite(in1, HIGH);
  digitalWrite(in2, LOW);
  Serial.begin(9600);
  Serial.println("Press button to switch fan modes: OFF, LOW, MEDIUM, HIGH.");
}

void loop() {
  if (digitalRead(modeButton) == LOW && lastModeButton == HIGH) {
    mode = mode + 1;
    if (mode > 3) {
      mode = 0;
    }

    if (mode == 0) {
      analogWrite(enA, 0);
      Serial.println("Mode OFF");
    }

    if (mode == 1) {
      analogWrite(enA, 90);
      Serial.println("Mode LOW");
    }

    if (mode == 2) {
      analogWrite(enA, 170);
      Serial.println("Mode MEDIUM");
    }

    if (mode == 3) {
      analogWrite(enA, 255);
      Serial.println("Mode HIGH");
    }

    delay(200);
  }

  lastModeButton = digitalRead(modeButton);
}
