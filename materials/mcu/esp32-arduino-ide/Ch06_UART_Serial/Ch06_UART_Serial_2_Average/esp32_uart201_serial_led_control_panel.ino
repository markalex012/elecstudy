const int ledPin = 2;

void setup() {
  Serial.begin(115200);
  pinMode(ledPin, OUTPUT);
  Serial.println("Send on or off.");
}

void loop() {
  if (Serial.available()) {
    String cmd = Serial.readStringUntil('\n');
    cmd.trim();
    if (cmd == "on") digitalWrite(ledPin, HIGH);
    if (cmd == "off") digitalWrite(ledPin, LOW);
  }
}
