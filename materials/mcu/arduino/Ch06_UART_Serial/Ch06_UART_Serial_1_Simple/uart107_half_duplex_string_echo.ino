String text;

void setup() {
  Serial.begin(9600);
  Serial.println("Half duplex: send a line and Arduino sends it back.");
}

void loop() {
  if (Serial.available() > 0) {
    text = Serial.readStringUntil('\n');
    text.trim();
    Serial.print("You wrote: ");
    Serial.println(text);
  }
}
