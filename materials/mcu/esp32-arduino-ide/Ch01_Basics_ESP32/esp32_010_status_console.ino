unsigned long lastTime = 0;
int statusMode = 0;

void setup() {
  Serial.begin(115200);
  Serial.println("ESP32 status console");
}

void loop() {
  if (millis() - lastTime >= 1000) {
    if (statusMode == 0) {
      Serial.println("Status: starting");
    }

    if (statusMode == 1) {
      Serial.println("Status: running");
    }

    if (statusMode == 2) {
      Serial.println("Status: ready");
    }

    statusMode++;
    if (statusMode > 2) {
      statusMode = 0;
    }

    lastTime = millis();
  }
}
