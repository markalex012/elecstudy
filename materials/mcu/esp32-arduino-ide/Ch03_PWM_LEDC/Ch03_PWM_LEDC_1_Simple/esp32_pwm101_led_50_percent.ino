const int ledPin = 2;
const int channelId = 0;

void setup() {
  ledcSetup(channelId, 5000, 8);
  ledcAttachPin(ledPin, channelId);
  ledcWrite(channelId, 128);
}

void loop() {
}
