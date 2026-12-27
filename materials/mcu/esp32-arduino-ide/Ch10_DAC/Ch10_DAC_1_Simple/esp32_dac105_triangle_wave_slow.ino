void setup() {}
void loop() { for (int value = 0; value < 256; value++) { dacWrite(25, value); delay(6); } for (int value = 255; value >= 0; value--) { dacWrite(25, value); delay(6); } }
