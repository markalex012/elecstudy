unsigned long lastUpdate = 0;
int valueA = 0;

void setup() {
  Serial.begin(115200);
  Serial.println("Send set:number");
}

void loop() {
  if (millis() - lastUpdate > 1000) {
    Serial.print("Dashboard value: ");
    Serial.println(valueA);
    lastUpdate = millis();
  }

  if (Serial.available()) {
    String cmd = Serial.readStringUntil('\n');
    cmd.trim();
    if (cmd.startsWith("set:")) valueA = cmd.substring(4).toInt();
  }
}
