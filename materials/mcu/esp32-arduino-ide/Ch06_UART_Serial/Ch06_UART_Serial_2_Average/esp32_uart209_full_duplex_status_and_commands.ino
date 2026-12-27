unsigned long lastStatus = 0;
int modeValue = 0;

void setup() {
  Serial.begin(115200);
  Serial.println("Send mode 0,1,2");
}

void loop() {
  if (millis() - lastStatus > 1000) {
    Serial.print("Current mode: ");
    Serial.println(modeValue);
    lastStatus = millis();
  }

  if (Serial.available()) {
    modeValue = constrain(Serial.parseInt(), 0, 2);
  }
}
