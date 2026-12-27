const int ledPin = 2;

void setup() {
  Serial.begin(115200);
  pinMode(ledPin, OUTPUT);
  Serial.println("Use LED:ON or LED:OFF");
}

void loop() {
  if (Serial.available()) {
    String cmd = Serial.readStringUntil('\n');
    cmd.trim();
    if (cmd == "LED:ON") digitalWrite(ledPin, HIGH);
    if (cmd == "LED:OFF") digitalWrite(ledPin, LOW);
  }
}
