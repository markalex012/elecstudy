String command;
int value = 0;

void setup() {
  pinMode(9, OUTPUT);
  Serial.begin(9600);
  Serial.println("Send PWM:number for example PWM:120");
}

void loop() {
  if (Serial.available() > 0) {
    command = Serial.readStringUntil('\n');
    command.trim();

    if (command.startsWith("PWM:")) {
      value = command.substring(4).toInt();

      if (value < 0) {
        value = 0;
      }

      if (value > 255) {
        value = 255;
      }

      analogWrite(9, value);
      Serial.print("PWM updated to ");
      Serial.println(value);
    }
  }
}
