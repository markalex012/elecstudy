void setup() {
  int i;

  Serial.begin(9600);
  Serial.println("Table of 5:");

  for (i = 1; i <= 10; i++) {
    Serial.print("5 x ");
    Serial.print(i);
    Serial.print(" = ");
    Serial.println(5 * i);
  }
}

void loop() {
}
