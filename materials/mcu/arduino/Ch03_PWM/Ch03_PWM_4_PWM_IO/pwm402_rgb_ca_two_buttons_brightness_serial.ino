const int redPin = 9;
const int greenPin = 10;
const int bluePin = 11;
const int upButton = 8;
const int downButton = 7;
int level = 255;
int lastUp = HIGH;
int lastDown = HIGH;

void setup() {
  pinMode(redPin, OUTPUT);
  pinMode(greenPin, OUTPUT);
  pinMode(bluePin, OUTPUT);
  pinMode(upButton, INPUT_PULLUP);
  pinMode(downButton, INPUT_PULLUP);
  Serial.begin(9600);
  Serial.println("CA RGB: UP button makes LED brighter, DOWN button makes LED dimmer.");
}

void loop() {
  if (digitalRead(upButton) == LOW && lastUp == HIGH) {
    level = level - 25;
    if (level < 0) {
      level = 0;
    }
    Serial.print("Brightness value = ");
    Serial.println(255 - level);
    delay(200);
  }

  if (digitalRead(downButton) == LOW && lastDown == HIGH) {
    level = level + 25;
    if (level > 255) {
      level = 255;
    }
    Serial.print("Brightness value = ");
    Serial.println(255 - level);
    delay(200);
  }

  lastUp = digitalRead(upButton);
  lastDown = digitalRead(downButton);

  analogWrite(redPin, level);
  analogWrite(greenPin, level);
  analogWrite(bluePin, level);
}
