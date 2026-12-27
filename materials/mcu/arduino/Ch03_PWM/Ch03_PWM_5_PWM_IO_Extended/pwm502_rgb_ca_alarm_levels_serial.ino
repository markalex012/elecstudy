const int redPin = 9;
const int greenPin = 10;
const int bluePin = 11;
const int nextButton = 8;
int level = 0;
int lastButton = HIGH;

void setup() {
  pinMode(redPin, OUTPUT);
  pinMode(greenPin, OUTPUT);
  pinMode(bluePin, OUTPUT);
  pinMode(nextButton, INPUT_PULLUP);
  Serial.begin(9600);
  Serial.println("Press button to switch alarm levels: safe, warning, danger.");
}

void loop() {
  if (digitalRead(nextButton) == LOW && lastButton == HIGH) {
    level = level + 1;
    if (level > 2) {
      level = 0;
    }

    if (level == 0) {
      analogWrite(redPin, 255);
      analogWrite(greenPin, 0);
      analogWrite(bluePin, 255);
      Serial.println("Level: SAFE");
    }

    if (level == 1) {
      analogWrite(redPin, 255);
      analogWrite(greenPin, 120);
      analogWrite(bluePin, 255);
      Serial.println("Level: WARNING");
    }

    if (level == 2) {
      analogWrite(redPin, 0);
      analogWrite(greenPin, 255);
      analogWrite(bluePin, 255);
      Serial.println("Level: DANGER");
    }

    delay(200);
  }

  lastButton = digitalRead(nextButton);
}
