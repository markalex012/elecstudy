const int sensorPin = A0;
const int buttonPin = 8;
const int ledPin = 9;
const int buzzerPin = 10;
char mode = 'l';
int lastButton = HIGH;
int paused = 0;

void setup() {
  pinMode(buttonPin, INPUT_PULLUP);
  pinMode(ledPin, OUTPUT);
  pinMode(buzzerPin, OUTPUT);
  Serial.begin(9600);
  Serial.println("Send l for LED mode or b for buzzer mode. Button pauses and resumes output.");
}

void loop() {
  if (Serial.available() > 0) {
    mode = Serial.read();
  }

  if (digitalRead(buttonPin) == LOW && lastButton == HIGH) {
    paused = !paused;
    if (paused == 1) {
      Serial.println("Output paused");
      analogWrite(ledPin, 0);
      noTone(buzzerPin);
    } else {
      Serial.println("Output resumed");
    }
    delay(200);
  }

  lastButton = digitalRead(buttonPin);

  if (paused == 0) {
    int value = analogRead(sensorPin);

    if (mode == 'l') {
      analogWrite(ledPin, map(value, 0, 1023, 0, 255));
      noTone(buzzerPin);
      Serial.print("LED mode value = ");
      Serial.println(value);
    }

    if (mode == 'b') {
      tone(buzzerPin, map(value, 0, 1023, 300, 2000));
      analogWrite(ledPin, 0);
      Serial.print("Buzzer mode value = ");
      Serial.println(value);
    }
  }

  delay(150);
}
