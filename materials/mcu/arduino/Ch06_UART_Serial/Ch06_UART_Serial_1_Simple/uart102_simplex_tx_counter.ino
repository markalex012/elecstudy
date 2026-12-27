int counter = 0;

void setup() {
  Serial.begin(9600);
  Serial.println("Simplex TX counter");
}

void loop() {
  Serial.print("Counter = ");
  Serial.println(counter);
  counter++;
  delay(1000);
}
