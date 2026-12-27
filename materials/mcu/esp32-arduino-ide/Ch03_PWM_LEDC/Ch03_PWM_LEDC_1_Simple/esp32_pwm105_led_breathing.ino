const int ledPin = 2;
const int channelId = 0;

void setup() {
  ledcSetup(channelId, 5000, 8);
  ledcAttachPin(ledPin, channelId);
}

void loop() {
  for (int duty = 0; duty <= 255; duty++) {
    ledcWrite(channelId, duty);
    delay(8);
  }
  for (int duty = 255; duty >= 0; duty--) {
    ledcWrite(channelId, duty);
    delay(8);
  }
}
