const int buttonPin = 13;

void setup() {
  Serial.begin(115200);
  pinMode(buttonPin, INPUT_PULLUP);
}

void loop() {
  int state = digitalRead(buttonPin);
  Serial.println(state == LOW ? "Pressed" : "Released");
  delay(300);
}
