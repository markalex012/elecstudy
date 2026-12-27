const int ledPin = 2;
const int channelId = 0;
int levels[] = {40, 100, 180, 255};

void setup() {
  ledcSetup(channelId, 5000, 8);
  ledcAttachPin(ledPin, channelId);
}

void loop() {
  for (int i = 0; i < 4; i++) {
    ledcWrite(channelId, levels[i]);
    delay(700);
  }
}
