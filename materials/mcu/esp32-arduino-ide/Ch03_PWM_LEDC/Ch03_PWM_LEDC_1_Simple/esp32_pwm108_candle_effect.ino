const int ledPin = 2;
const int channelId = 0;

void setup() {
  randomSeed(micros());
  ledcSetup(channelId, 5000, 8);
  ledcAttachPin(ledPin, channelId);
}

void loop() {
  int duty = random(130, 256);
  ledcWrite(channelId, duty);
  delay(random(40, 120));
}
