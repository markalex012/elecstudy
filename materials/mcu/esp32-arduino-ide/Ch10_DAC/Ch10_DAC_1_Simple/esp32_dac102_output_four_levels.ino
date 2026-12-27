int levels[] = {0, 64, 128, 255};
void setup() {}
void loop() { for (int i = 0; i < 4; i++) { dacWrite(25, levels[i]); delay(800); } }
