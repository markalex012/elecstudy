unsigned long sampleId = 0;

void setup() {
  Serial.begin(115200);
}

void loop() {
  Serial.print("ID=");
  Serial.print(sampleId++);
  Serial.print(",TIME=");
  Serial.println(millis());
  delay(700);
}
