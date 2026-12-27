unsigned long lastTime = 0;
char command;
int mode = 0;
int ledState = LOW;

void setup() {
  pinMode(8, OUTPUT);
  Serial.begin(9600);
  Serial.println("Dashboard commands: m=next mode, l=toggle LED");
}

void loop() {
  if (Serial.available() > 0) {
    command = Serial.read();

    if (command == 'm') {
      mode++;
      if (mode > 2) {
        mode = 0;
      }
    }

    if (command == 'l') {
      ledState = !ledState;
      digitalWrite(8, ledState);
    }
  }

  if (millis() - lastTime >= 1000) {
    Serial.print("Mode=");
    Serial.print(mode);
    Serial.print(" LED=");
    Serial.println(ledState);
    lastTime = millis();
  }
}
