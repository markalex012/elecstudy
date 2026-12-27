unsigned long sampleNumber = 0;
unsigned long lastTime = 0;

void setup() {
  Serial.begin(9600);
  Serial.println("Sample,Millis");
}

void loop() {
  if (millis() - lastTime >= 1000) {
    Serial.print(sampleNumber);
    Serial.print(",");
    Serial.println(millis());
    sampleNumber++;
    lastTime = millis();
  }
}
