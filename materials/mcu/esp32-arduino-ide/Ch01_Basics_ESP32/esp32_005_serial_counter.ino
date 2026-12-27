int counter = 0;

void setup() {
  Serial.begin(115200);
  Serial.println("ESP32 counter starts now");
}

void loop() {
  Serial.print("Counter = ");
  Serial.println(counter);
  counter++;
  delay(1000);
}
