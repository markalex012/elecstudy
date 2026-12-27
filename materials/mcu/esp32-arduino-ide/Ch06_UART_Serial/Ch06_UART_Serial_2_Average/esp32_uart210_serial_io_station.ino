const int ledPin = 2;
bool running = false;
unsigned long lastBlink = 0;

void setup() {
  Serial.begin(115200);
  pinMode(ledPin, OUTPUT);
  Serial.println("Commands: start, stop, on, off");
}

void loop() {
  if (running && millis() - lastBlink > 300) {
    digitalWrite(ledPin, !digitalRead(ledPin));
    lastBlink = millis();
  }

  if (Serial.available()) {
    String cmd = Serial.readStringUntil('\n');
    cmd.trim();
    if (cmd == "start") running = true;
    if (cmd == "stop") running = false;
    if (cmd == "on") digitalWrite(ledPin, HIGH);
    if (cmd == "off") digitalWrite(ledPin, LOW);
  }
}
