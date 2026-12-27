void setup() {}
void loop() { for (int value = 255; value >= 0; value--) { dacWrite(25, value); delay(15); } }
