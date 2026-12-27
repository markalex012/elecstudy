String text;
int pwmValue = 0;

void setup() {
  pinMode(9, OUTPUT);
  Serial.begin(9600);
  Serial.println("Type a number from 0 to 255 to set LED brightness.");
}

void loop() {
  if (Serial.available() > 0) {
    text = Serial.readStringUntil('\n');
    text.trim();
    pwmValue = text.toInt();

    if (pwmValue < 0) {
      pwmValue = 0;
    }

    if (pwmValue > 255) {
      pwmValue = 255;
    }

    analogWrite(9, pwmValue);
    Serial.print("PWM set to ");
    Serial.println(pwmValue);
  }
}
