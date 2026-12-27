String word;

void setup() {
  Serial.begin(9600);
  Serial.println("Simplex RX: send a word and press Enter.");
}

void loop() {
  if (Serial.available() > 0) {
    word = Serial.readStringUntil('\n');
    word.trim();
  }
}
