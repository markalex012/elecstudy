void setup() {
  Serial.begin(115200);
  Serial.println("Commands: a,b,c");
}

void loop() {
  if (Serial.available()) {
    char c = Serial.read();
    if (c == 'a') Serial.println("Mode A selected");
    if (c == 'b') Serial.println("Mode B selected");
    if (c == 'c') Serial.println("Mode C selected");
  }
}
