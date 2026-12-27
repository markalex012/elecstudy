int counterValue = 0;

void setup() {
  Serial.begin(115200);
}

void loop() {
  Serial.print("Counter: ");
  Serial.println(counterValue++);
  delay(700);
}
