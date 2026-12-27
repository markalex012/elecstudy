unsigned long lastPrint = 0;
int counterValue = 0;
bool running = true;

void setup() {
  Serial.begin(115200);
  Serial.println("Send stop or go.");
}

void loop() {
  if (millis() - lastPrint > 700) {
    if (running) {
      Serial.print("Live counter: ");
      Serial.println(counterValue++);
    }
    lastPrint = millis();
  }

  if (Serial.available()) {
    String cmd = Serial.readStringUntil('\n');
    cmd.trim();
    if (cmd == "stop") running = false;
    if (cmd == "go") running = true;
  }
}
