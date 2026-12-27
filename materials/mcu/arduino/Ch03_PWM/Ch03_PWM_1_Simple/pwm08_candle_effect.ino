const int ledPin = 9;
int level;

void setup() {
  pinMode(ledPin, OUTPUT);
  randomSeed(analogRead(A0));
}

void loop() {
  level = random(120, 256);
  analogWrite(ledPin, level);
  delay(random(40, 120));
}
