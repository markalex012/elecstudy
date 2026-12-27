char command;
unsigned long lastTime = 0;
int mode = 0;

void setup() {
  Serial.begin(9600);
  Serial.println("Full duplex status + commands");
  Serial.println("0=idle, 1=run, 2=alarm");
}

void loop() {
  if (Serial.available() > 0) {
    command = Serial.read();

    if (command == '0') {
      mode = 0;
    }

    if (command == '1') {
      mode = 1;
    }

    if (command == '2') {
      mode = 2;
    }
  }

  if (millis() - lastTime >= 1000) {
    if (mode == 0) {
      Serial.println("Status: IDLE");
    }

    if (mode == 1) {
      Serial.println("Status: RUNNING");
    }

    if (mode == 2) {
      Serial.println("Status: ALARM");
    }

    lastTime = millis();
  }
}
