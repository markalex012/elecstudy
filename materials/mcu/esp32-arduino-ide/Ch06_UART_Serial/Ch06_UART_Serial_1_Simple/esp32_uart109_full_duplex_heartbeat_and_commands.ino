unsigned long lastBeat = 0;

void setup() {
  Serial.begin(115200);
  Serial.println("Type any command while heartbeat is running.");
}

void loop() {
  if (millis() - lastBeat > 1000) {
    Serial.println("Heartbeat");
    lastBeat = millis();
  }

  if (Serial.available()) {
    String cmd = Serial.readStringUntil('\n');
    cmd.trim();
    Serial.print("Command: ");
    Serial.println(cmd);
  }
}
