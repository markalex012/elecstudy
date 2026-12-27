char command;
unsigned long lastTime = 0;
int counter = 0;
int pauseState = 0;

void setup() {
  Serial.begin(9600);
  Serial.println("Full duplex live counter");
  Serial.println("Type p to pause, r to run, z to zero.");
}

void loop() {
  if (Serial.available() > 0) {
    command = Serial.read();

    if (command == 'p') {
      pauseState = 1;
      Serial.println("Counter paused");
    }

    if (command == 'r') {
      pauseState = 0;
      Serial.println("Counter running");
    }

    if (command == 'z') {
      counter = 0;
      Serial.println("Counter reset");
    }
  }

  if (millis() - lastTime >= 1000) {
    if (pauseState == 0) {
      Serial.print("Live counter = ");
      Serial.println(counter);
      counter++;
    }
    lastTime = millis();
  }
}
