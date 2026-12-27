void setup() {}
void loop() { for (int value = 0; value < 256; value++) { dacWrite(25, value); delayMicroseconds(800); } }
