const int redPin = 9;
const int greenPin = 10;
const int bluePin = 11;
const int nextButton = 8;
int scene = 0;
int lastButton = HIGH;

void setup() {
  pinMode(redPin, OUTPUT);
  pinMode(greenPin, OUTPUT);
  pinMode(bluePin, OUTPUT);
  pinMode(nextButton, INPUT_PULLUP);
  Serial.begin(9600);
  Serial.println("Press button to select RGB scene: sunset, ocean, forest, ice.");
}

void loop() {
  if (digitalRead(nextButton) == LOW && lastButton == HIGH) {
    scene = scene + 1;
    if (scene > 3) {
      scene = 0;
    }

    if (scene == 0) {
      analogWrite(redPin, 255);
      analogWrite(greenPin, 80);
      analogWrite(bluePin, 0);
      Serial.println("Scene: sunset");
    }

    if (scene == 1) {
      analogWrite(redPin, 0);
      analogWrite(greenPin, 120);
      analogWrite(bluePin, 255);
      Serial.println("Scene: ocean");
    }

    if (scene == 2) {
      analogWrite(redPin, 30);
      analogWrite(greenPin, 255);
      analogWrite(bluePin, 40);
      Serial.println("Scene: forest");
    }

    if (scene == 3) {
      analogWrite(redPin, 180);
      analogWrite(greenPin, 255);
      analogWrite(bluePin, 255);
      Serial.println("Scene: ice");
    }

    delay(200);
  }

  lastButton = digitalRead(nextButton);
}
