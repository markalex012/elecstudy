int randomNumber;

void setup() {
  Serial.begin(115200);
  randomSeed(micros());
  Serial.println("ESP32 random number demo");
}

void loop() {
  randomNumber = random(1, 101);
  Serial.print("Random number = ");
  Serial.println(randomNumber);
  delay(1000);
}
