int counter = 0;

void setup() {
  Serial.begin(9600);
  Serial.println("Counter starts now:");
}

void loop() {
  Serial.print("Counter = ");
  Serial.println(counter);
  counter = counter + 1;
  delay(1000);
}
