const int redPin = 9;
const int greenPin = 10;
const int bluePin = 11;
const int saveButton = 8;
const int plusButton = 7;
const int minusButton = 6;
int brightness = 100;
int savedBrightness = 100;
int lastSave = HIGH;
int lastPlus = HIGH;
int lastMinus = HIGH;

void setup() {
  pinMode(redPin, OUTPUT);
  pinMode(greenPin, OUTPUT);
  pinMode(bluePin, OUTPUT);
  pinMode(saveButton, INPUT_PULLUP);
  pinMode(plusButton, INPUT_PULLUP);
  pinMode(minusButton, INPUT_PULLUP);
  Serial.begin(9600);
  Serial.println("PLUS/MINUS change brightness. SAVE button stores and restores it.");
}

void loop() {
  if (digitalRead(plusButton) == LOW && lastPlus == HIGH) {
    brightness = brightness + 20;
    if (brightness > 255) {
      brightness = 255;
    }
    Serial.print("Brightness = ");
    Serial.println(brightness);
    delay(200);
  }

  if (digitalRead(minusButton) == LOW && lastMinus == HIGH) {
    brightness = brightness - 20;
    if (brightness < 0) {
      brightness = 0;
    }
    Serial.print("Brightness = ");
    Serial.println(brightness);
    delay(200);
  }

  if (digitalRead(saveButton) == LOW && lastSave == HIGH) {
    if (savedBrightness != brightness) {
      savedBrightness = brightness;
      Serial.print("Saved brightness = ");
      Serial.println(savedBrightness);
    } else {
      brightness = savedBrightness;
      Serial.println("Stored brightness restored");
    }
    delay(200);
  }

  lastPlus = digitalRead(plusButton);
  lastMinus = digitalRead(minusButton);
  lastSave = digitalRead(saveButton);

  analogWrite(redPin, brightness);
  analogWrite(greenPin, 0);
  analogWrite(bluePin, brightness / 2);
}
